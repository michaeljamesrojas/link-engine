#include "Renderer.h"
#include "../platform/Window.h"
#include <iostream>

SDL_Renderer* Renderer::s_Renderer = nullptr;
TTF_Font* Renderer::s_Font = nullptr;
SDL_Texture* Renderer::s_SceneTarget = nullptr;
int Renderer::s_SceneWidth = 0;
int Renderer::s_SceneHeight = 0;

bool Renderer::Init() {
    s_Renderer = SDL_CreateRenderer(Window::GetSDLWindow(), -1, SDL_RENDERER_ACCELERATED);
    if (!s_Renderer) {
        std::cout << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }
    return InitTTF();
}

bool Renderer::InitTTF() {
    if (TTF_Init() == -1) {
        std::cout << "SDL_ttf could not initialize! TTF_Error: " << TTF_GetError() << std::endl;
        return false;
    }
    return true;
}

void Renderer::Shutdown() {
    if (s_SceneTarget) {
        SDL_DestroyTexture(s_SceneTarget);
        s_SceneTarget = nullptr;
    }

    if (s_Font) {
        TTF_CloseFont(s_Font);
        s_Font = nullptr;
    }
    TTF_Quit();

    if (s_Renderer) {
        SDL_DestroyRenderer(s_Renderer);
        s_Renderer = nullptr;
    }
}

void Renderer::SetDrawColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    SDL_SetRenderDrawColor(s_Renderer, r, g, b, a);
}

void Renderer::Clear() {
    SDL_RenderClear(s_Renderer);
}

void Renderer::DrawRect(int x, int y, int w, int h) {
    SDL_Rect rect = { x, y, w, h };
    SDL_RenderFillRect(s_Renderer, &rect);
}

void Renderer::Present() {
    SDL_RenderPresent(s_Renderer);
}

bool Renderer::LoadFont(const char* path, int size) {
    if (s_Font) {
        TTF_CloseFont(s_Font);
    }
    s_Font = TTF_OpenFont(path, size);
    if (!s_Font) {
        std::cout << "Failed to load font! TTF_Error: " << TTF_GetError() << std::endl;
        return false;
    }
    return true;
}

void Renderer::DrawText(const char* text, int x, int y, Color color) {
    if (!s_Font) return;

    SDL_Color sdlColor = { color.r, color.g, color.b, color.a };
    SDL_Surface* surface = TTF_RenderText_Solid(s_Font, text, sdlColor);
    if (!surface) return;

    SDL_Texture* texture = SDL_CreateTextureFromSurface(s_Renderer, surface);
    if (!texture) {
        SDL_FreeSurface(surface);
        return;
    }

    SDL_Rect destRect = { x, y, surface->w, surface->h };
    SDL_RenderCopy(s_Renderer, texture, nullptr, &destRect);

    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}

bool Renderer::CreateSceneTarget(int width, int height) {
    if (s_SceneTarget)
        SDL_DestroyTexture(s_SceneTarget);

    s_SceneTarget = SDL_CreateTexture(
        s_Renderer, SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET, width, height
    );

    if (!s_SceneTarget) return false;

    s_SceneWidth = width;
    s_SceneHeight = height;
    return true;
}

void Renderer::BeginSceneTarget() {
    SDL_SetRenderTarget(s_Renderer, s_SceneTarget);
}

void Renderer::EndSceneTarget() {
    SDL_SetRenderTarget(s_Renderer, nullptr);
}

void* Renderer::GetSceneTexture() {
    return static_cast<void*>(s_SceneTarget);
}
