#include "app/JekyllApp.hpp"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_wgpu.h>
#include <span>

jekyll::JekyllApp::JekyllApp()
    : m_webGpuDriver(), m_sdlDriver(m_webGpuDriver), m_imguiDriver(m_webGpuDriver, m_sdlDriver)
{}

jekyll::JekyllApp::~JekyllApp() {}

int jekyll::JekyllApp::Run()
{
    bool isRunning{true};
    int returnCode{0};
    SDL_Event sdlEvent;

    while (isRunning)
    {
        while (m_sdlDriver.Poll(sdlEvent))
        {
            m_imguiDriver.ProcessEvent(sdlEvent);

            if (sdlEvent.type == SDL_EVENT_QUIT)
            {
                isRunning = false;
                continue;
            }
        }

        BeginFrame();
        Render();
        EndFrame();
    }

    return returnCode;
}

void jekyll::JekyllApp::BeginFrame() { m_imguiDriver.BeginFrame(); }

void jekyll::JekyllApp::Render()
{
    // Build the ImGui draw lists for this frame.
    m_imguiDriver.Render();

    auto& windowSurface = m_sdlDriver.GetWindowSurface();

    // Get the next render target for the window surface.
    wgpu::SurfaceTexture curSurfaceTex{};
    windowSurface.GetCurrentTexture(&curSurfaceTex);

    // Create a view of the render target.
    wgpu::TextureView curSurfaceTexView = m_webGpuDriver.CreateTextureView(
        curSurfaceTex.texture, wgpu::TextureFormat::RGBA8Unorm, wgpu::TextureViewDimension::e2D);

    // Package the render target view as a color attachment for a render pass.
    wgpu::RenderPassColorAttachment colorAttach = m_webGpuDriver.CreateRenderPassColorAttachment(curSurfaceTexView);

    // TODO: Draw the Jekyll scene to the render target.
    {
        wgpu::RenderPassEncoder jekyllRenderPass = m_webGpuDriver.BeginRenderPass(&colorAttach, 1);
        // m_jekyllContext.Render(jekyllRenderPass);
        m_webGpuDriver.EndRenderPass(jekyllRenderPass);
    }

    // Prevent the ImGui pass from clobbering the Jekyll pass.
    colorAttach.loadOp = wgpu::LoadOp::Load;

    // Draw ImGui to the render target.
    {
        wgpu::RenderPassEncoder imguiRenderPass = m_webGpuDriver.BeginRenderPass(&colorAttach, 1);
        m_imguiDriver.Draw(imguiRenderPass);
        m_webGpuDriver.EndRenderPass(imguiRenderPass);
    }

    // Display the next render target to the window.
    windowSurface.Present();
    // Advance WebGPU's state by a frame (clean up resources, invoke async callbacks).
    m_webGpuDriver.Tick();
}

void jekyll::JekyllApp::EndFrame() {}
