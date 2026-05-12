#pragma once

#include <string>

class GameObject;
class Scene;
struct PropertyDescriptor;
struct ImVec2;

enum class EditorMode {
    Edit,
    Play
};

class Editor {
public:
    static bool Init();
    static void Shutdown();
    static void ProcessEvent(const void* sdlEvent);
    static void BeginFrame();
    static void EndFrame();

    static bool IsPlaying();
    static GameObject* GetSelectedObject();

private:
    static void BeginImGuiFrame();
    static void DrawDockSpace();
    static void DrawMenuBar();
    static void DrawFileMenu();
    static void DrawPlayStopToggle();

    static void NewProject();
    static void OpenProject();
    static void SaveProject();
    static void NewScene();
    static void SaveScene();
    static void SaveSceneAs();
    static void OpenScene();
    static void CreateDefaultScene();
    static void LoadDefaultScene();
    static void UpdateDefaultScenePath();
    static void UpdateWindowTitle();
    static void DrawHierarchyPanel();
    static void DrawHierarchyToolbar();
    static void DrawHierarchyObjectList(Scene* scene);
    static void DrawInspectorPanel();
    static void DrawComponentInspector(GameObject* object);
    static void DrawAddComponentButton(GameObject* object);
    static void DrawPropertyWidget(PropertyDescriptor& prop);
    static void DrawViewportPanel();
    static void DrawViewportImage();
    static float FitScaleToRegion(const ImVec2& region, float width, float height);
    static void CenterCursorForImage(const ImVec2& region, const ImVec2& imageSize);
    static std::string GenerateUniqueName(Scene* scene);

    static EditorMode s_Mode;
    static GameObject* s_SelectedObject;
    static std::string s_CurrentScenePath;
};
