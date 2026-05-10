#pragma once

#include <string>

class GameObject;
class Scene;
struct PropertyDescriptor;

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
    static void DrawPlayStopToggle();
    static void DrawHierarchyPanel();
    static void DrawHierarchyToolbar();
    static void DrawHierarchyObjectList(Scene* scene);
    static void DrawInspectorPanel();
    static void DrawComponentInspector(GameObject* object);
    static void DrawAddComponentButton(GameObject* object);
    static void DrawPropertyWidget(PropertyDescriptor& prop);
    static void DrawViewportPanel();
    static std::string GenerateUniqueName(Scene* scene);

    static EditorMode s_Mode;
    static GameObject* s_SelectedObject;
};
