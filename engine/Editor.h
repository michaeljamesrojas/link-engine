#pragma once

class GameObject;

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
    static EditorMode s_Mode;
    static GameObject* s_SelectedObject;
};
