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
        WindowSurfaceCreationFailed = -4,
        WindowCreationFailed = -3,
        SdlInitError = -2,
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
        const wgpu::Surface& GetWindowSurface() const { return m_windowSurface; }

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

        wgpu::Surface m_windowSurface{nullptr};

        float m_displayScale{1.0f};
        JekyllSdlState m_state{JekyllSdlState::Uninitialized};
    };
} // namespace jekyll
