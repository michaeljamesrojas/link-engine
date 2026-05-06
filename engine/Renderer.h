#pragma once
#include <SDL.h>
#include <SDL_ttf.h>

class Renderer {
public:
    static bool Init(const char* title, int width, int height);
    static void Shutdown();

    static void SetDrawColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a);
    static void Clear();
    static void DrawRect(int x, int y, int w, int h);
    static void Present();

    // Text rendering
    static bool LoadFont(const char* path, int size);
    static void DrawText(const char* text, int x, int y);

    // Accessors for subsystems that need raw SDL handles (e.g., Editor/ImGui)
    static SDL_Window* GetSDLWindow() { return s_Window; }
    static SDL_Renderer* GetSDLRenderer() { return s_Renderer; }

private:
    static SDL_Window* s_Window;
    static SDL_Renderer* s_Renderer;
    static TTF_Font* s_Font;
};
