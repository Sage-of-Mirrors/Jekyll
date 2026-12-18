#include "viewer/JekyllViewerContext.hpp"

#include <imgui.h>
#include <imgui_internal.h>
#include <webgpu/webgpu_cpp.h>

jekyll::JekyllViewerContext::JekyllViewerContext()
    : m_showScenePanel(true), m_showViewportsPanel(true), m_showNodeInfoPanel(true)
{}

jekyll::JekyllViewerContext::~JekyllViewerContext() {}

void jekyll::JekyllViewerContext::Render()
{
    RenderScenePanel();
    RenderViewportsPanel();
    RenderNodeInfoPanel();
}

void jekyll::JekyllViewerContext::RenderScenePanel()
{
    if (!m_showScenePanel)
    {
        return;
    }

    if (ImGui::Begin("Model Scenegraph", &m_showScenePanel, ImGuiWindowFlags_NoCollapse))
    {
    }
    ImGui::End();
}

void jekyll::JekyllViewerContext::RenderViewportsPanel()
{
    if (!m_showViewportsPanel)
    {
        return;
    }

    if (ImGui::Begin("Viewports", &m_showViewportsPanel, ImGuiWindowFlags_NoCollapse))
    {
    }
    ImGui::End();
}

void jekyll::JekyllViewerContext::RenderNodeInfoPanel()
{
    if (!m_showNodeInfoPanel)
    {
        return;
    }

    if (ImGui::Begin("Scenegraph Node Info", &m_showNodeInfoPanel, ImGuiWindowFlags_NoCollapse))
    {
    }
    ImGui::End();
}

void jekyll::JekyllViewerContext::OnOpenModel(std::shared_ptr<chirp::binary::ChirpBinary> model)
{
    // TODO: Prepare the renderable object from the shared_ptr.
}
