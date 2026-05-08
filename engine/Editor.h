#pragma once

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

private:
    static EditorMode s_Mode;
};
