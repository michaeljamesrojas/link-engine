#include "Renderer.h"
#include <iostream>

SDL_Window* Renderer::s_Window = nullptr;
SDL_Renderer* Renderer::s_Renderer = nullptr;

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

    return true;
}

void Renderer::Shutdown() {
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
