#include "app/JekyllApp.hpp"

#include <libchirp/libchirp.hpp>

#include <SDL3/SDL.h>
#include <chrono>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_wgpu.h>
#include <imgui_internal.h>
#include <iostream>
#include <span>

namespace
{
    // constexpr long long kFrameIntervalMs{16};
    constexpr std::chrono::milliseconds kFrameIntervalMs{16};
    constexpr wgpu::Color kClearColor{0.39, 0.58, 0.93, 1.0};

    constexpr char kImGuiDockspaceName[]{"dockspaceMain"};
} // namespace

jekyll::JekyllApp::JekyllApp()
    : m_webGpuDriver(), m_sdlDriver(m_webGpuDriver), m_isImGuiInitialized(false), m_imguiMainDockspaceId(0),
      m_imguiSceneDockspaceId(0), m_imguiViewportsDockspaceId(0), m_imguiNodeInfoDockspaceId(0),
      m_imguiMaterialEditorDockspaceId(0), m_isRunning(false), m_returnCode(0), m_loadedModel(nullptr)
{
    if (m_webGpuDriver.GetDriverState() != JekyllWebGpuState::Initialized)
    {
        m_returnCode = -1;
        return;
    }
    if (m_sdlDriver.GetDriverState() != JekyllSdlState::Initialized)
    {
        m_returnCode = -2;
        return;
    }

    chirp::Init();
    InitImGui();

    m_isRunning = true;
}

jekyll::JekyllApp::~JekyllApp() { DestroyImGui(); }

void jekyll::JekyllApp::InitImGui()
{
    if (m_isImGuiInitialized)
    {
        return;
    }

    ImGui::CreateContext();
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;

    float dispScale = m_sdlDriver.GetDisplayScale();
    style.ScaleAllSizes(dispScale);
    style.FontScaleDpi = dispScale;

    ImGui_ImplSDL3_InitForOther(m_sdlDriver.GetWindowSdlHandle());

    ImGui_ImplWGPU_InitInfo init_info{};
    init_info.Device = m_webGpuDriver.GetDevice().Get();
    init_info.RenderTargetFormat = WGPUTextureFormat_RGBA8Unorm;

    ImGui_ImplWGPU_Init(&init_info);

    m_isImGuiInitialized = true;
}

void jekyll::JekyllApp::DestroyImGui()
{
    if (!m_isImGuiInitialized)
    {
        return;
    }

    ImGui_ImplWGPU_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

int jekyll::JekyllApp::Run()
{
    SDL_Event sdlEvent{};
    auto lastFrameTime = std::chrono::steady_clock::now();

    while (m_isRunning)
    {
        while (m_sdlDriver.Poll(sdlEvent))
        {
            ImGui_ImplSDL3_ProcessEvent(&sdlEvent);

            if (sdlEvent.type == SDL_EVENT_QUIT)
            {
                m_isRunning = false;
                continue;
            }
        }

        if (std::chrono::steady_clock::now() - lastFrameTime >= kFrameIntervalMs)
        {
            RenderFrame();
            lastFrameTime += kFrameIntervalMs;
        }
    }

    return m_returnCode;
}

void jekyll::JekyllApp::ConfigureImGuiDocking()
{
    ImGui::DockBuilderAddNode(m_imguiMainDockspaceId, ImGuiDockNodeFlags_DockSpace);
    ImGui::DockBuilderSetNodeSize(m_imguiMainDockspaceId, ImGui::GetMainViewport()->Size);

    m_imguiViewportsDockspaceId = m_imguiMainDockspaceId;

    ImGui::DockBuilderSplitNode(m_imguiViewportsDockspaceId, ImGuiDir_Left, 1.0f / 6.0f, &m_imguiSceneDockspaceId,
                                &m_imguiViewportsDockspaceId);
    ImGui::DockBuilderSplitNode(m_imguiViewportsDockspaceId, ImGuiDir_Right, 1.0f / 6.0f, &m_imguiNodeInfoDockspaceId,
                                &m_imguiViewportsDockspaceId);
    ImGui::DockBuilderSplitNode(m_imguiNodeInfoDockspaceId, ImGuiDir_Right, 1.0f / 6.0f,
                                &m_imguiMaterialEditorDockspaceId, &m_imguiNodeInfoDockspaceId);

    ImGui::DockBuilderDockWindow("Model Scenegraph", m_imguiSceneDockspaceId);
    ImGui::DockBuilderDockWindow("Viewports", m_imguiViewportsDockspaceId);
    ImGui::DockBuilderDockWindow("Scenegraph Node Info", m_imguiNodeInfoDockspaceId);
    ImGui::DockBuilderDockWindow("Material Editor", m_imguiMaterialEditorDockspaceId);

    ImGui::DockBuilderFinish(m_imguiMainDockspaceId);
}

void jekyll::JekyllApp::RenderFrame()
{
    ImGui_ImplWGPU_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    RenderMenuBar();

    m_imguiMainDockspaceId = ImGui::GetID(kImGuiDockspaceName);
    if (ImGui::DockBuilderGetNode(m_imguiMainDockspaceId) == nullptr)
    {
        ConfigureImGuiDocking();
    }

    ImGui::DockSpaceOverViewport(m_imguiMainDockspaceId, ImGui::GetMainViewport(),
                                 ImGuiDockNodeFlags_PassthruCentralNode);

    m_viewerContext.Render();
    m_editorContext.Render();

    // Build the ImGui draw lists for this frame.
    ImGui::Render();

    // Get the next render target for the window surface.
    wgpu::SurfaceTexture nextSurfaceTex{};
    m_sdlDriver.GetNextWindowTexture(nextSurfaceTex);

    // Create a view of the render target.
    wgpu::TextureViewDescriptor viewDesc{.format = nextSurfaceTex.texture.GetFormat(),
                                         .dimension = wgpu::TextureViewDimension::e2D};
    wgpu::TextureView nextSurfaceTexView = nextSurfaceTex.texture.CreateView(&viewDesc);

    // Package the render target view as a color attachment for a render pass.
    wgpu::RenderPassColorAttachment colorAttach{.view = nextSurfaceTexView,
                                                .loadOp = wgpu::LoadOp::Clear,
                                                .storeOp = wgpu::StoreOp::Store,
                                                .clearValue = kClearColor};

    // Draw ImGui to the render target.
    {
        wgpu::RenderPassEncoder imguiRenderPass = m_webGpuDriver.BeginRenderPass(1, &colorAttach);
        ImGui_ImplWGPU_RenderDrawData(ImGui::GetDrawData(), imguiRenderPass.Get());
        m_webGpuDriver.EndRenderPass(imguiRenderPass);
    }

    // Display the next render target to the window.
    m_sdlDriver.Present();
    // Advance WebGPU's state by a frame (clean up resources, invoke async callbacks).
    m_webGpuDriver.Tick();
}

void jekyll::JekyllApp::RenderMenuBar()
{
    if (ImGui::BeginMainMenuBar())
    {
        // File menu.
        if (ImGui::BeginMenu("File"))
        {
            if (ImGui::MenuItem("Open model", "Ctrl+O"))
            {
                OnRequestOpenModel();
            }
            if (ImGui::MenuItem("Save model", "Ctrl+S"))
            {
                OnRequestSaveModel();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "Alt+F4"))
            {
                OnRequestExit();
            }

            ImGui::EndMenu();
        }

        // View menu.
        if (ImGui::BeginMenu("View"))
        {
            if (ImGui::MenuItem("Viewports"))
            {
                m_viewerContext.ShowViewportsPanel();
            }
            if (ImGui::MenuItem("Model Scenegraph"))
            {
                m_viewerContext.ShowScenePanel();
            }
            if (ImGui::MenuItem("Scenegraph Node Info"))
            {
                m_viewerContext.ShowNodeInfoPanel();
            }
            if (ImGui::MenuItem("Material Editor"))
            {
                m_editorContext.ShowEditor();
            }
            ImGui::EndMenu();
        }

        // Help menu.
        if (ImGui::BeginMenu("Help"))
        {
            if (ImGui::MenuItem("About Jekyll"))
            {
                OnRequestShowAbout();
            }

            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }
}

void jekyll::JekyllApp::OnRequestOpenModel()
{
    // TODO: Open an "open file" dialog for .chirb/.chirm files.
    OpenModel("D:\\Github\\CHIRP\\examples\\test.chirb");
}

void jekyll::JekyllApp::OnRequestSaveModel()
{
    // TODO: Open a "save file" dialog for .chirb/.chirm files.
    SaveModel("D:\\Github\\CHIRP\\examples\\jekyll_test.chirb");
}

void jekyll::JekyllApp::OnRequestExit()
{
    // TODO: Open a "are you sure you'd like to quit?" dialog.
    m_isRunning = false;
}

void jekyll::JekyllApp::OnRequestShowAbout()
{
    // TODO: open an "about" dialog.
}

void jekyll::JekyllApp::OpenModel(const std::filesystem::path& openFilePath)
{
    if (!std::filesystem::exists(openFilePath))
    {
        return;
    }

    auto backup = m_loadedModel;

    m_loadedModel = std::make_shared<chirp::binary::ChirpBinary>();
    if (m_loadedModel->Import(openFilePath))
    {
        m_loadedModel = backup;
        return;
    }

    m_viewerContext.OnOpenModel(m_loadedModel);
    m_editorContext.OnOpenModel(m_loadedModel);
}

void jekyll::JekyllApp::SaveModel(const std::filesystem::path& saveFilePath)
{
    if (!m_loadedModel)
    {
        return;
    }

    if (auto parentPath = saveFilePath.parent_path(); !std::filesystem::exists(parentPath))
    {
        std::filesystem::create_directories(parentPath);
    }

    m_loadedModel->Export(saveFilePath);
}
