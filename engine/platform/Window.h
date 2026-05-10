#pragma once

struct SDL_Window;

class Window {
public:
    static bool Init(const char* title, int width, int height);
    static void Shutdown();

    static void SetTitle(const char* title);
    static int GetWidth() { return s_Width; }
    static int GetHeight() { return s_Height; }

    // Raw handle for subsystems that need it (Renderer, Editor/ImGui)
    static SDL_Window* GetSDLWindow() { return s_Window; }

private:
    static SDL_Window* s_Window;
    static int s_Width;
    static int s_Height;
};
