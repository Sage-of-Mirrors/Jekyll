#pragma once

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
        void InitImGui();
        void DestroyImGui();

        void BeginFrame();
        void RenderFrame();
        void EndFrame();

        void RenderMenuBar();

        void OnRequestOpenModel();
        void OnRequestSaveModel();
        void OnRequestExit();
        void OnRequestShowAbout();

        JekyllWebGpuDriver m_webGpuDriver;
        JekyllSdlDriver m_sdlDriver;

        bool m_isImGuiInitialized;
        bool m_isRunning;
        int m_returnCode;
    };
} // namespace jekyll
