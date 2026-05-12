#include "Editor.h"
#include "Project.h"
#include "../platform/Window.h"
#include "../rendering/Renderer.h"
#include "../ecs/SceneManager.h"
#include "../ecs/GameObject.h"
#include "../ecs/Serializer.h"
#include "../reflection/Reflection.h"
#include "../shared/Math.h"
#include <imgui.h>
#include <imgui_impl_sdl2.h>
#include <imgui_impl_sdlrenderer2.h>
#include <tinyfiledialogs.h>
#include <filesystem>

EditorMode Editor::s_Mode = EditorMode::Edit;
GameObject* Editor::s_SelectedObject = nullptr;
std::string Editor::s_CurrentScenePath;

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

    DrawFileMenu();
    ImGui::Separator();
    DrawPlayStopToggle();

    ImGui::EndMenuBar();
}

void Editor::DrawFileMenu() {
    if (!ImGui::BeginMenu("File")) return;

    if (ImGui::MenuItem("New Project"))  NewProject();
    if (ImGui::MenuItem("Open Project")) OpenProject();
    if (ImGui::MenuItem("Save Project", nullptr, false, Project::IsOpen())) SaveProject();
    ImGui::Separator();
    if (ImGui::MenuItem("New Scene"))    NewScene();
    if (ImGui::MenuItem("Open Scene"))  OpenScene();
    if (ImGui::MenuItem("Save Scene"))  SaveScene();
    if (ImGui::MenuItem("Save Scene As")) SaveSceneAs();
    ImGui::Separator();
    if (ImGui::MenuItem("Exit")) { /* TODO: application quit */ }

    ImGui::EndMenu();
}

void Editor::NewProject() {
    const char* folder = tinyfd_selectFolderDialog("Select Project Folder", "");
    if (!folder) return;

    const char* name = tinyfd_inputBox("Project Name", "Enter a name for your project:", "NewProject");
    if (!name) return;

    Serializer::CreateProject(folder, name);
    NewScene();
    CreateDefaultScene();
    UpdateWindowTitle();
}

void Editor::OpenProject() {
    const char* filters[] = { "*.linkproject" };
    const char* path = tinyfd_openFileDialog(
        "Open Project", "", 1, filters, "Link Engine Project (*.linkproject)", 0);

    if (!path) return;

    Serializer::LoadProject(path);
    NewScene();
    LoadDefaultScene();
    UpdateWindowTitle();
}

void Editor::SaveProject() {
    SaveScene();
    UpdateDefaultScenePath();
    Serializer::SaveProject();
}

void Editor::UpdateWindowTitle() {
    if (Project::IsOpen()) {
        std::string title = "Link Engine - " + Project::GetName();
        Window::SetTitle(title.c_str());
    } else {
        Window::SetTitle("Link Engine");
    }
}

void Editor::CreateDefaultScene() {
    Scene* scene = SceneManager::GetActiveScene();
    if (!scene) return;

    s_CurrentScenePath = Project::GetScenesDirectory() + "/scene.json";
    Serializer::SaveScene(scene, s_CurrentScenePath);
    UpdateDefaultScenePath();
    Serializer::SaveProject();
}

void Editor::LoadDefaultScene() {
    if (!Project::IsOpen()) return;

    const std::string& defaultScene = Project::GetDefaultScene();
    if (defaultScene.empty()) return;

    std::string fullPath = Project::GetDirectory() + "/" + defaultScene;
    if (!std::filesystem::exists(fullPath)) return;

    Scene* scene = SceneManager::GetActiveScene();
    if (!scene) return;

    s_CurrentScenePath = fullPath;
    scene->Clear();
    Serializer::LoadScene(scene, s_CurrentScenePath);
}

void Editor::UpdateDefaultScenePath() {
    if (!Project::IsOpen() || s_CurrentScenePath.empty()) return;

    namespace fs = std::filesystem;
    fs::path scenePath = fs::path(s_CurrentScenePath);
    fs::path projectDir = fs::path(Project::GetDirectory());
    fs::path relative = fs::relative(scenePath, projectDir);
    Project::SetDefaultScene(relative.string());
}

void Editor::NewScene() {
    Scene* scene = SceneManager::GetActiveScene();
    if (!scene) return;

    s_SelectedObject = nullptr;
    s_CurrentScenePath.clear();
    scene->Clear();
}

void Editor::SaveScene() {
    Scene* scene = SceneManager::GetActiveScene();
    if (!scene) return;

    if (!s_CurrentScenePath.empty()) {
        Serializer::SaveScene(scene, s_CurrentScenePath);
        return;
    }

    SaveSceneAs();
}

void Editor::SaveSceneAs() {
    Scene* scene = SceneManager::GetActiveScene();
    if (!scene) return;

    std::string defaultPath = "scene.json";
    if (Project::IsOpen())
        defaultPath = Project::GetScenesDirectory() + "/scene.json";

    const char* filters[] = { "*.json" };
    const char* path = tinyfd_saveFileDialog(
        "Save Scene", defaultPath.c_str(), 1, filters, "Scene Files (*.json)");

    if (!path) return;

    s_CurrentScenePath = path;
    Serializer::SaveScene(scene, s_CurrentScenePath);
}

void Editor::OpenScene() {
    Scene* scene = SceneManager::GetActiveScene();
    if (!scene) return;

    std::string defaultPath = "";
    if (Project::IsOpen())
        defaultPath = Project::GetScenesDirectory() + "/";

    const char* filters[] = { "*.json" };
    const char* path = tinyfd_openFileDialog(
        "Open Scene", defaultPath.c_str(), 1, filters, "Scene Files (*.json)", 0);

    if (!path) return;

    s_SelectedObject = nullptr;
    s_CurrentScenePath = path;
    scene->Clear();
    Serializer::LoadScene(scene, s_CurrentScenePath);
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

    DrawHierarchyToolbar();
    ImGui::Separator();

    Scene* activeScene = SceneManager::GetActiveScene();
    if (activeScene) {
        DrawHierarchyObjectList(activeScene);
    } else {
        ImGui::TextDisabled("(no active scene)");
    }

    ImGui::End();
}

void Editor::DrawHierarchyToolbar() {
    ImGui::Text("Scene Objects");
    ImGui::SameLine(ImGui::GetWindowWidth() - 30.0f);

    Scene* activeScene = SceneManager::GetActiveScene();
    if (ImGui::SmallButton("+") && activeScene) {
        auto obj = std::make_unique<GameObject>();
        obj->name = GenerateUniqueName(activeScene);
        s_SelectedObject = obj.get();
        activeScene->AddGameObject(std::move(obj));
    }
}

void Editor::DrawHierarchyObjectList(Scene* scene) {
    GameObject* objectToDelete = nullptr;
    const auto& objects = scene->GetGameObjects();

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

        if (ImGui::BeginPopupContextItem()) {
            if (ImGui::MenuItem("Delete")) {
                objectToDelete = obj;
            }
            ImGui::EndPopup();
        }
    }

    if (objectToDelete) {
        if (s_SelectedObject == objectToDelete) {
            s_SelectedObject = nullptr;
        }
        scene->RemoveGameObject(objectToDelete);
    }
}

void Editor::DrawInspectorPanel() {
    ImGui::Begin("Inspector");

    if (s_SelectedObject) {
        ImGui::Text("%s", s_SelectedObject->name.c_str());
        ImGui::Separator();
        DrawComponentInspector(s_SelectedObject);
        ImGui::Spacing();
        DrawAddComponentButton(s_SelectedObject);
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

void Editor::DrawAddComponentButton(GameObject* object) {
    float buttonWidth = ImGui::GetContentRegionAvail().x;
    if (ImGui::Button("Add Component", ImVec2(buttonWidth, 0))) {
        ImGui::OpenPopup("AddComponentPopup");
    }

    if (ImGui::BeginPopup("AddComponentPopup")) {
        const auto& factories = Reflection::GetComponentFactories();
        for (const auto& factory : factories) {
            bool alreadyExists = factory.exists(object);
            if (alreadyExists) {
                ImGui::BeginDisabled();
            }

            if (ImGui::MenuItem(factory.name.c_str())) {
                factory.create(object);
            }

            if (alreadyExists) {
                ImGui::EndDisabled();
            }
        }

        if (factories.empty()) {
            ImGui::TextDisabled("(no component types registered)");
        }

        ImGui::EndPopup();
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

std::string Editor::GenerateUniqueName(Scene* scene) {
    const auto& objects = scene->GetGameObjects();
    int counter = 1;

    while (true) {
        std::string candidate = "GameObject (" + std::to_string(counter) + ")";
        bool taken = false;
        for (const auto& obj : objects) {
            if (obj->name == candidate) {
                taken = true;
                break;
            }
        }
        if (!taken) return candidate;
        ++counter;
    }
}

void Editor::DrawViewportPanel() {
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("Viewport", nullptr,
        ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

    DrawViewportImage();

    ImGui::End();
    ImGui::PopStyleVar();
}

void Editor::DrawViewportImage() {
    void* texture = Renderer::GetSceneTexture();
    if (!texture) return;

    ImVec2 availableSize = ImGui::GetContentRegionAvail();
    float sceneW = static_cast<float>(Renderer::GetSceneTargetWidth());
    float sceneH = static_cast<float>(Renderer::GetSceneTargetHeight());

    float scale = FitScaleToRegion(availableSize, sceneW, sceneH);
    ImVec2 imageSize(sceneW * scale, sceneH * scale);

    CenterCursorForImage(availableSize, imageSize);
    ImGui::Image(reinterpret_cast<ImTextureID>(texture), imageSize);
}

float Editor::FitScaleToRegion(const ImVec2& region, float width, float height) {
    float scaleX = region.x / width;
    float scaleY = region.y / height;
    return (scaleX < scaleY) ? scaleX : scaleY;
}

void Editor::CenterCursorForImage(const ImVec2& region, const ImVec2& imageSize) {
    float offsetX = (region.x - imageSize.x) * 0.5f;
    float offsetY = (region.y - imageSize.y) * 0.5f;
    ImVec2 cursorPos = ImGui::GetCursorPos();
    ImGui::SetCursorPos(ImVec2(cursorPos.x + offsetX, cursorPos.y + offsetY));
}
