#include "Renderer.h"
#include <iostream>

SDL_Window* Renderer::s_Window = nullptr;
SDL_Renderer* Renderer::s_Renderer = nullptr;
TTF_Font* Renderer::s_Font = nullptr;

bool Renderer::Init(const char* title, int width, int height) {
    s_Window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN);
    if (!s_Window) {
        std::cout << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }

    s_Renderer = SDL_CreateRenderer(s_Window, -1, SDL_RENDERER_ACCELERATED);
    if (!s_Renderer) {
        std::cout << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(s_Window);
        return false;
    }

    if (TTF_Init() == -1) {
        std::cout << "SDL_ttf could not initialize! TTF_Error: " << TTF_GetError() << std::endl;
        return false;
    }

    return true;
}

void Renderer::Shutdown() {
    if (s_Font) {
        TTF_CloseFont(s_Font);
        s_Font = nullptr;
    }
    TTF_Quit();

    if (s_Renderer) {
        SDL_DestroyRenderer(s_Renderer);
        s_Renderer = nullptr;
    }
    if (s_Window) {
        SDL_DestroyWindow(s_Window);
        s_Window = nullptr;
    }
}

void Renderer::SetDrawColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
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

void Renderer::DrawText(const char* text, int x, int y) {
    if (!s_Font) return;

    SDL_Color color = { 255, 255, 255, 255 }; // White text
    SDL_Surface* surface = TTF_RenderText_Solid(s_Font, text, color);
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
