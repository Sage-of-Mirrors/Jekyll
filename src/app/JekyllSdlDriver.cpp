#include "app/JekyllSdlDriver.hpp"

#include "app/JekyllWebGpuDriver.hpp"

#include <SDL3/SDL.h>

jekyll::JekyllSdlDriver::JekyllSdlDriver(const JekyllWebGpuDriver& wgpuDriver)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        m_state = JekyllSdlState::SdlInitError;
        return;
    }

    m_displayScale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());

    m_sdlWindow.m_windowHandle =
        SDL_CreateWindow("Jekyll", GetScaledWindowWidth(), GetScaledWindowHeight(), SDL_WINDOW_RESIZABLE);
    if (!m_sdlWindow.m_windowHandle)
    {
        m_state = JekyllSdlState::WindowCreationFailed;
        return;
    }

    m_windowSurface = wgpuDriver.CreateHwndSurface(m_sdlWindow.m_windowHandle);
    if (!m_windowSurface)
    {
        m_state = JekyllSdlState::WindowSurfaceCreationFailed;
        return;
    }

    wgpuDriver.ConfigureSurface(m_windowSurface, GetScaledWindowWidth(), GetScaledWindowHeight(),
                                wgpu::TextureFormat::RGBA8Unorm, wgpu::TextureUsage::RenderAttachment);

    m_state = JekyllSdlState::Initialized;
}

jekyll::JekyllSdlDriver::~JekyllSdlDriver()
{
    if (m_windowSurface)
    {
        m_windowSurface.Unconfigure();
        m_windowSurface = nullptr;
    }

    if (m_sdlWindow.m_windowHandle)
    {
        SDL_DestroyWindow(m_sdlWindow.m_windowHandle);
        m_sdlWindow.m_windowHandle = nullptr;
    }

    SDL_Quit();
}

bool jekyll::JekyllSdlDriver::Poll(SDL_Event& event)
{
    bool result = SDL_PollEvent(&event);

    // TODO: React to window resize event, etc. here.

    return result;
}
