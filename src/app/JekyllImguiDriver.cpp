#include "app/JekyllImguiDriver.hpp"

#include "app/JekyllSdlDriver.hpp"
#include "app/JekyllWebGpuDriver.hpp"

#include <SDL3/SDL.h>
#include <array>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_wgpu.h>

namespace
{
    constexpr std::array<WGPUTextureFormat, 4> kPreferredSurfaceFormats = {
        WGPUTextureFormat_BGRA8Unorm, WGPUTextureFormat_RGBA8Unorm, WGPUTextureFormat_BGRA8UnormSrgb,
        WGPUTextureFormat_RGBA8UnormSrgb};

    WGPUTextureFormat SelectSurfaceFormat(const WGPUSurfaceCapabilities& capabilities)
    {
        for (WGPUTextureFormat preferredFormat : kPreferredSurfaceFormats)
        {
            for (size_t n = 0; n < capabilities.formatCount; n++)
            {
                if (capabilities.formats[n] == preferredFormat)
                {
                    return preferredFormat;
                }
            }
        }

        return capabilities.formatCount > 0 ? capabilities.formats[0] : WGPUTextureFormat_Undefined;
    }
} // namespace

jekyll::JekyllImguiDriver::JekyllImguiDriver(const JekyllWebGpuDriver& wgpuDriver, const JekyllSdlDriver& sdlDriver)
{
    if (sdlDriver.GetDriverState() != JekyllSdlState::Initialized)
    {
        return;
    }

    ImGui::CreateContext();

    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;

    style.ScaleAllSizes(sdlDriver.GetDisplayScale());
    style.FontScaleDpi = sdlDriver.GetDisplayScale();

    ImGui_ImplSDL3_InitForOther(sdlDriver.GetWindowSdlHandle());

    ImGui_ImplWGPU_InitInfo init_info;
    init_info.Device = wgpuDriver.GetDevice().Get();
    init_info.NumFramesInFlight = 3;
    init_info.RenderTargetFormat = WGPUTextureFormat_RGBA8Unorm;
    init_info.DepthStencilFormat = WGPUTextureFormat_Undefined;

    ImGui_ImplWGPU_Init(&init_info);
}

jekyll::JekyllImguiDriver::~JekyllImguiDriver()
{
    ImGui_ImplWGPU_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

void jekyll::JekyllImguiDriver::ProcessEvent(const SDL_Event& event) { ImGui_ImplSDL3_ProcessEvent(&event); }

void jekyll::JekyllImguiDriver::BeginFrame()
{
    ImGui_ImplWGPU_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void jekyll::JekyllImguiDriver::Render()
{
    if (m_showDemoWindow)
    {
        ImGui::ShowDemoWindow(&m_showDemoWindow);
    }

    //{
    //    static float f = 0.0f;
    //    static int counter = 0;

    //    ImGui::Begin("Hello, world!"); // Create a window called "Hello, world!" and append into it.

    //    ImGui::Text("This is some useful text.");          // Display some text (you can use format strings too)
    //    ImGui::Checkbox("Demo Window", &m_showDemoWindow); // Edit bools storing our window open/close state
    //    // ImGui::Checkbox("Another Window", &show_another_window);

    //    ImGui::SliderFloat("float", &f, 0.0f, 1.0f); // Edit 1 float using a slider from 0.0f to 1.0f
    //    // ImGui::ColorEdit3("clear color", (float*)&clear_color); // Edit 3 floats representing a color

    //    if (ImGui::Button(
    //            "Button")) // Buttons return true when clicked (most widgets return true when edited/activated)
    //        counter++;
    //    ImGui::SameLine();
    //    ImGui::Text("counter = %d", counter);

    //    //ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
    //    ImGui::End();
    //}

    ImGui::Render();
}

void jekyll::JekyllImguiDriver::Draw(wgpu::RenderPassEncoder& pass)
{
    ImGui_ImplWGPU_RenderDrawData(ImGui::GetDrawData(), pass.Get());
}
