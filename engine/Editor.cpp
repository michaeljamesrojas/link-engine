#include "Editor.h"
#include "Window.h"
#include "Renderer.h"
#include <imgui.h>
#include <imgui_impl_sdl2.h>
#include <imgui_impl_sdlrenderer2.h>

EditorMode Editor::s_Mode = EditorMode::Edit;

bool Editor::Init() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui::StyleColorsDark();

    if (!ImGui_ImplSDL2_InitForSDLRenderer(Window::GetSDLWindow(), Renderer::GetSDLRenderer())) {
        return false;
    }

    if (!ImGui_ImplSDLRenderer2_Init(Renderer::GetSDLRenderer())) {
        return false;
    }

    return true;
}

void Editor::Shutdown() {
    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
}

void Editor::ProcessEvent(const void* sdlEvent) {
    ImGui_ImplSDL2_ProcessEvent(static_cast<const SDL_Event*>(sdlEvent));
}

void Editor::BeginFrame() {
    ImGui_ImplSDLRenderer2_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();

    // --- Full-window DockSpace ---
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGui::SetNextWindowViewport(viewport->ID);

    ImGuiWindowFlags dockspaceFlags =
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus |
        ImGuiWindowFlags_MenuBar;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    ImGui::Begin("DockSpace", nullptr, dockspaceFlags);
    ImGui::PopStyleVar(3);

    ImGuiID dockspaceId = ImGui::GetID("LinkEngineDockSpace");
    ImGui::DockSpace(dockspaceId, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_None);

    // --- Menu Bar ---
    if (ImGui::BeginMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("New Scene")) { /* TODO */ }
            if (ImGui::MenuItem("Open Scene")) { /* TODO */ }
            if (ImGui::MenuItem("Save Scene")) { /* TODO */ }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit")) { /* TODO */ }
            ImGui::EndMenu();
        }

        // --- Play/Stop Toggle Button ---
        ImGui::Separator();
        if (s_Mode == EditorMode::Edit) {
            if (ImGui::MenuItem("Play")) {
                s_Mode = EditorMode::Play;
            }
        } else {
            if (ImGui::MenuItem("Stop")) {
                s_Mode = EditorMode::Edit;
            }
        }

        ImGui::EndMenuBar();
    }

    ImGui::End(); // DockSpace

    // --- Hierarchy Panel ---
    ImGui::Begin("Hierarchy");
    ImGui::Text("Scene Objects");
    ImGui::Separator();
    ImGui::TextDisabled("(no objects yet)");
    ImGui::End();

    // --- Inspector Panel ---
    ImGui::Begin("Inspector");
    ImGui::Text("Properties");
    ImGui::Separator();
    ImGui::TextDisabled("(select an object)");
    ImGui::End();

    // --- Viewport Panel ---
    ImGui::Begin("Viewport");
    ImGui::TextDisabled("(game viewport — render-to-texture coming soon)");
    ImGui::End();
}

void Editor::EndFrame() {
    ImGui::Render();
    ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), Renderer::GetSDLRenderer());
}

bool Editor::IsPlaying() {
    return s_Mode == EditorMode::Play;
}
