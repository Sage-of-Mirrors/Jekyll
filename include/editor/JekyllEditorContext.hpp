#pragma once

#include <memory>

namespace chirp::binary
{
    class ChirpBinary;
} // namespace chirp::binary

namespace jekyll
{
    class JekyllEditorContext
    {
    public:
        JekyllEditorContext();
        ~JekyllEditorContext();

        void ShowEditor()
        {
            if (!m_showEditor)
            {
                m_showEditor = true;
            }
        }

        void Render();

        void OnOpenModel(std::shared_ptr<chirp::binary::ChirpBinary> model);

    private:
        void RenderEditorPanel();

        bool m_showEditor;
    };
} // namespace jekyll