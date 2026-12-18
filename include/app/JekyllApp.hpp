#pragma once

#include "app/JekyllSdlDriver.hpp"
#include "app/JekyllWebGpuDriver.hpp"
#include "editor/JekyllEditorContext.hpp"
#include "viewer/JekyllViewerContext.hpp"

#include <filesystem>
#include <memory>

namespace chirp::binary
{
    class ChirpBinary;
}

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
        void ConfigureImGuiDocking();
        void DestroyImGui();

        void RenderFrame();

        void RenderMenuBar();

        void OnRequestOpenModel();
        void OnRequestSaveModel();
        void OnRequestExit();
        void OnRequestShowAbout();

        void OpenModel(const std::filesystem::path& openFilePath);
        void SaveModel(const std::filesystem::path& saveFilePath);

        JekyllWebGpuDriver m_webGpuDriver;
        JekyllSdlDriver m_sdlDriver;

        JekyllEditorContext m_editorContext;
        JekyllViewerContext m_viewerContext;

        bool m_isImGuiInitialized;
        unsigned int m_imguiMainDockspaceId;
        unsigned int m_imguiSceneDockspaceId;
        unsigned int m_imguiViewportsDockspaceId;
        unsigned int m_imguiNodeInfoDockspaceId;
        unsigned int m_imguiMaterialEditorDockspaceId;

        bool m_isRunning;
        int m_returnCode;

        std::shared_ptr<chirp::binary::ChirpBinary> m_loadedModel;
    };
} // namespace jekyll
