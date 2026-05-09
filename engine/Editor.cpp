#include "Editor.h"
#include "Window.h"
#include "Renderer.h"
#include "SceneManager.h"
#include "GameObject.h"
#include "Reflection.h"
#include "Math.h"
#include <imgui.h>
#include <imgui_impl_sdl2.h>
#include <imgui_impl_sdlrenderer2.h>

EditorMode Editor::s_Mode = EditorMode::Edit;
GameObject* Editor::s_SelectedObject = nullptr;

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
    BeginImGuiFrame();
    DrawDockSpace();
    DrawHierarchyPanel();
    DrawInspectorPanel();
    DrawViewportPanel();
}

void Editor::EndFrame() {
    ImGui::Render();
    ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), Renderer::GetSDLRenderer());
}

bool Editor::IsPlaying() {
    return s_Mode == EditorMode::Play;
}

GameObject* Editor::GetSelectedObject() {
    return s_SelectedObject;
}

// --- Private methods (step-down order: high-level first, low-level last) ---

void Editor::BeginImGuiFrame() {
    ImGui_ImplSDLRenderer2_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();
}

void Editor::DrawDockSpace() {
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGui::SetNextWindowViewport(viewport->ID);

    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus |
        ImGuiWindowFlags_MenuBar;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    ImGui::Begin("DockSpace", nullptr, flags);
    ImGui::PopStyleVar(3);

    ImGuiID dockspaceId = ImGui::GetID("LinkEngineDockSpace");
    ImGui::DockSpace(dockspaceId, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_None);

    DrawMenuBar();

    ImGui::End();
}

void Editor::DrawMenuBar() {
    if (!ImGui::BeginMenuBar()) return;

    if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("New Scene")) { /* TODO */ }
        if (ImGui::MenuItem("Open Scene")) { /* TODO */ }
        if (ImGui::MenuItem("Save Scene")) { /* TODO */ }
        ImGui::Separator();
        if (ImGui::MenuItem("Exit")) { /* TODO */ }
        ImGui::EndMenu();
    }

    ImGui::Separator();
    DrawPlayStopToggle();

    ImGui::EndMenuBar();
}

void Editor::DrawPlayStopToggle() {
    if (s_Mode == EditorMode::Edit) {
        if (ImGui::MenuItem("Play")) {
            s_Mode = EditorMode::Play;
        }
    } else {
        if (ImGui::MenuItem("Stop")) {
            s_Mode = EditorMode::Edit;
        }
    }
}

void Editor::DrawHierarchyPanel() {
    ImGui::Begin("Hierarchy");
    ImGui::Text("Scene Objects");
    ImGui::Separator();

    Scene* activeScene = SceneManager::GetActiveScene();
    if (activeScene) {
        const auto& objects = activeScene->GetGameObjects();
        for (size_t i = 0; i < objects.size(); ++i) {
            GameObject* obj = objects[i].get();
            bool isSelected = (s_SelectedObject == obj);

            ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_Leaf
                                     | ImGuiTreeNodeFlags_NoTreePushOnOpen;
            if (isSelected) {
                flags |= ImGuiTreeNodeFlags_Selected;
            }

            ImGui::TreeNodeEx(
                reinterpret_cast<void*>(static_cast<intptr_t>(i)),
                flags,
                "%s",
                obj->name.c_str()
            );

            if (ImGui::IsItemClicked()) {
                s_SelectedObject = obj;
            }
        }
    } else {
        ImGui::TextDisabled("(no active scene)");
    }

    ImGui::End();
}

void Editor::DrawInspectorPanel() {
    ImGui::Begin("Inspector");

    if (s_SelectedObject) {
        ImGui::Text("%s", s_SelectedObject->name.c_str());
        ImGui::Separator();
        DrawComponentInspector(s_SelectedObject);
    } else {
        ImGui::TextDisabled("(select an object)");
    }

    ImGui::End();
}

void Editor::DrawComponentInspector(GameObject* object) {
    const auto& components = object->GetComponents();
    for (size_t i = 0; i < components.size(); ++i) {
        Component* comp = components[i].get();
        const std::string& compName = Reflection::GetName(comp);

        ImGui::PushID(static_cast<int>(i));
        if (ImGui::CollapsingHeader(compName.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
            PropertyList props = Reflection::GetProperties(comp);
            for (auto& prop : props) {
                DrawPropertyWidget(prop);
            }
        }
        ImGui::PopID();
    }
}

void Editor::DrawPropertyWidget(PropertyDescriptor& prop) {
    switch (prop.type) {
        case PropertyType::Float:
            ImGui::DragFloat(prop.name.c_str(), static_cast<float*>(prop.data), 0.1f);
            break;
        case PropertyType::Int:
            ImGui::DragInt(prop.name.c_str(), static_cast<int*>(prop.data));
            break;
        case PropertyType::Vector2: {
            Vector2* v = static_cast<Vector2*>(prop.data);
            ImGui::DragFloat2(prop.name.c_str(), &v->x, 0.1f);
            break;
        }
        case PropertyType::Color: {
            Color* c = static_cast<Color*>(prop.data);
            float col[4] = {
                c->r / 255.0f,
                c->g / 255.0f,
                c->b / 255.0f,
                c->a / 255.0f
            };
            if (ImGui::ColorEdit4(prop.name.c_str(), col)) {
                c->r = static_cast<uint8_t>(col[0] * 255.0f);
                c->g = static_cast<uint8_t>(col[1] * 255.0f);
                c->b = static_cast<uint8_t>(col[2] * 255.0f);
                c->a = static_cast<uint8_t>(col[3] * 255.0f);
            }
            break;
        }
    }
}

void Editor::DrawViewportPanel() {
    ImGui::Begin("Viewport");
    ImGui::TextDisabled("(game viewport — render-to-texture coming soon)");
    ImGui::End();
}
