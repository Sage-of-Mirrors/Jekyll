#pragma once

#include <cstdint>
#include <webgpu/webgpu_cpp.h>

struct SDL_Window;
union SDL_Event;

namespace jekyll
{
    class JekyllWebGpuDriver;

    enum class JekyllSdlState : int8_t
    {
        WindowSurfaceCreationFailed = -5,
        WindowCreationFailed = -4,
        SdlInitError = -3,
        WebGpuDriverNotInitialized = -2,
        Uninitialized = -1,
        Initialized = 0
    };

    class JekyllSdlDriver
    {
    public:
        JekyllSdlDriver(const JekyllWebGpuDriver& wgpuDriver);
        ~JekyllSdlDriver();

        bool Poll(SDL_Event& evt);

        uint32_t GetRawWindowWidth() const { return m_sdlWindow.m_width; }
        uint32_t GetRawWindowHeight() const { return m_sdlWindow.m_height; }

        uint32_t GetScaledWindowWidth() const { return static_cast<uint32_t>(m_sdlWindow.m_width * m_displayScale); }
        uint32_t GetScaledWindowHeight() const { return static_cast<uint32_t>(m_sdlWindow.m_height * m_displayScale); }

        SDL_Window* GetWindowSdlHandle() const { return m_sdlWindow.m_windowHandle; }
        void GetNextWindowTexture(wgpu::SurfaceTexture& dest) const { m_windowSurface.GetCurrentTexture(&dest); }
        void Present() const { m_windowSurface.Present(); }

        float GetDisplayScale() const { return m_displayScale; }
        JekyllSdlState GetDriverState() const { return m_state; }

    private:
        static constexpr uint32_t kWindowDefaultWidth{1080};
        static constexpr uint32_t kWindowDefaultHeight{720};

        struct JekyllSdlWindow
        {
            uint32_t m_width{kWindowDefaultWidth};
            uint32_t m_height{kWindowDefaultHeight};
            SDL_Window* m_windowHandle{nullptr};
        } m_sdlWindow;

        float m_displayScale;
        wgpu::Surface m_windowSurface;

        JekyllSdlState m_state;
    };
} // namespace jekyll
