#include "app/JekyllApp.hpp"

#include <SDL3/SDL.h>
#include <chrono>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_wgpu.h>
#include <iostream>
#include <span>

namespace
{
    constexpr long long kFrameIntervalMs{16};
    constexpr wgpu::Color kClearColor{0.39, 0.58, 0.93, 1.0};
} // namespace

jekyll::JekyllApp::JekyllApp()
    : m_webGpuDriver(), m_sdlDriver(m_webGpuDriver), m_isImGuiInitialized(false), m_isRunning(false), m_returnCode(0)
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
    std::chrono::system_clock::time_point lastFrameTime{};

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

        auto curTime = std::chrono::system_clock::now();
        auto timeDiffCount = std::chrono::duration_cast<std::chrono::milliseconds>(curTime - lastFrameTime).count();
        if (timeDiffCount >= kFrameIntervalMs)
        {
            lastFrameTime = curTime;

            BeginFrame();
            RenderFrame();
            EndFrame();
        }
    }

    return m_returnCode;
}

void jekyll::JekyllApp::BeginFrame()
{
    ImGui_ImplWGPU_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void jekyll::JekyllApp::RenderFrame()
{
    RenderMenuBar();

    ImGui::ShowDemoWindow(nullptr);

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

    // TODO: Draw the Jekyll scene to the render target.
    {
        wgpu::RenderPassEncoder jekyllRenderPass = m_webGpuDriver.BeginRenderPass(1, &colorAttach);
        // m_jekyllContext.Render(jekyllRenderPass);
        m_webGpuDriver.EndRenderPass(jekyllRenderPass);
    }

    // Prevent the ImGui pass from clobbering the Jekyll pass.
    colorAttach.loadOp = wgpu::LoadOp::Load;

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

void jekyll::JekyllApp::EndFrame() {}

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
    // TODO: Open a CHIRP model (CHIRB/CHIRM).
}

void jekyll::JekyllApp::OnRequestSaveModel()
{
    // TODO: Save a CHIRP model (CHIRB/CHIRM).
}

void jekyll::JekyllApp::OnRequestExit()
{
    // TODO: Confirm with user if they would like to exit Jekyll.
    m_isRunning = false;
}

void jekyll::JekyllApp::OnRequestShowAbout()
{
    // TODO: Show "About" popup.
}
