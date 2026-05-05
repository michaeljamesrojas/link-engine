#pragma once
#include <SDL.h>

class Renderer {
public:
    static bool Init(const char* title, int width, int height);
    static void Shutdown();

    static void SetDrawColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a);
    static void Clear();
    static void DrawRect(int x, int y, int w, int h);
    static void Present();

private:
    static SDL_Window* s_Window;
    static SDL_Renderer* s_Renderer;
};
