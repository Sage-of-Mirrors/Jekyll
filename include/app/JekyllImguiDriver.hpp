#pragma once

struct SDL_Window;
union SDL_Event;

namespace wgpu
{
    class RenderPassEncoder;
} // namespace wgpu

namespace jekyll
{
    class JekyllSdlDriver;
    class JekyllWebGpuDriver;

    class JekyllImguiDriver
    {
    public:
        JekyllImguiDriver(const JekyllWebGpuDriver& wgpuDriver, const JekyllSdlDriver& sdlDriver);
        ~JekyllImguiDriver();

        void ProcessEvent(const SDL_Event& event);

        void BeginFrame();
        void Render();
        void Draw(wgpu::RenderPassEncoder& pass);

    private:
        bool m_showDemoWindow{true};
    };
} // namespace jekyll
