#include "editor/JekyllEditorContext.hpp"

#include <imgui.h>

jekyll::JekyllEditorContext::JekyllEditorContext() : m_showEditor(false) {}

jekyll::JekyllEditorContext::~JekyllEditorContext() {}

void jekyll::JekyllEditorContext::Render()
{
    if (!m_showEditor)
    {
        return;
    }

    RenderEditorPanel();
}

void jekyll::JekyllEditorContext::RenderEditorPanel()
{
    if (ImGui::Begin("Material Editor", &m_showEditor))
    {
    }
    ImGui::End();
}

void jekyll::JekyllEditorContext::OnOpenModel(std::shared_ptr<chirp::binary::ChirpBinary> model)
{
    // TODO: Extract references to the materials in the shared_ptr for easy access.
}
