#pragma once

class Editor {
public:
    static bool Init();
    static void Shutdown();
    static void BeginFrame();
    static void EndFrame();
};
