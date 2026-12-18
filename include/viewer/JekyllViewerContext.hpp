#pragma once

#include <libchirp/ChirpBinary.hpp>

#include <memory>

namespace chirp::binary
{
    class ChirpBinary;
} // namespace chirp::binary

namespace jekyll
{
    class JekyllViewerContext
    {
    public:
        JekyllViewerContext();
        ~JekyllViewerContext();

        void Render();

        void ShowScenePanel()
        {
            if (!m_showScenePanel)
            {
                m_showScenePanel = true;
            }
        }

        void ShowViewportsPanel()
        {
            if (!m_showViewportsPanel)
            {
                m_showViewportsPanel = true;
            }
        }

        void ShowNodeInfoPanel()
        {
            if (!m_showNodeInfoPanel)
            {
                m_showNodeInfoPanel = true;
            }
        }

        void OnOpenModel(std::shared_ptr<chirp::binary::ChirpBinary> model);

    private:
        void RenderScenePanel();
        void RenderViewportsPanel();
        void RenderNodeInfoPanel();

        bool m_showScenePanel;
        bool m_showViewportsPanel;
        bool m_showNodeInfoPanel;
    };
} // namespace jekyll
