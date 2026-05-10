#pragma once
#include "../shared/Math.h"
#include <cstdint>
#include <SDL.h>
#include <SDL_ttf.h>

class Renderer {
public:
    static bool Init();
    static void Shutdown();

    static void SetDrawColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a);
    static void Clear();
    static void DrawRect(int x, int y, int w, int h);
    static void Present();

    // Text rendering
    static bool LoadFont(const char* path, int size);
    static void DrawText(const char* text, int x, int y, Color color = {255, 255, 255, 255});

    // Render-to-texture for editor viewport
    static bool CreateSceneTarget(int width, int height);
    static void BeginSceneTarget();
    static void EndSceneTarget();
    static void* GetSceneTexture();
    static int GetSceneTargetWidth() { return s_SceneWidth; }
    static int GetSceneTargetHeight() { return s_SceneHeight; }

    // Raw handle for subsystems that need it (e.g., Editor/ImGui)
    static SDL_Renderer* GetSDLRenderer() { return s_Renderer; }

private:
    static bool InitTTF();

    static SDL_Renderer* s_Renderer;
    static TTF_Font* s_Font;
    static SDL_Texture* s_SceneTarget;
    static int s_SceneWidth;
    static int s_SceneHeight;
};
