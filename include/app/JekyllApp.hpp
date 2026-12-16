#pragma once

#include "app/JekyllImguiDriver.hpp"
#include "app/JekyllSdlDriver.hpp"
#include "app/JekyllWebGpuDriver.hpp"

namespace jekyll
{
    class JekyllApp
    {
    public:
        JekyllApp();
        ~JekyllApp();

        int Run();

    private:
        void BeginFrame();
        void Render();
        void EndFrame();

        JekyllWebGpuDriver m_webGpuDriver;
        JekyllSdlDriver m_sdlDriver;
        JekyllImguiDriver m_imguiDriver;
    };
} // namespace jekyll
