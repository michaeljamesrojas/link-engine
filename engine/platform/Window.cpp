#include "Window.h"
#include <SDL.h>
#include <iostream>

SDL_Window* Window::s_Window = nullptr;
int Window::s_Width = 0;
int Window::s_Height = 0;

bool Window::Init(const char* title, int width, int height) {
    s_Window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN);
    if (!s_Window) {
        std::cout << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }

    s_Width = width;
    s_Height = height;
    return true;
}

void Window::SetTitle(const char* title) {
    if (s_Window)
        SDL_SetWindowTitle(s_Window, title);
}

void Window::Shutdown() {
    if (s_Window) {
        SDL_DestroyWindow(s_Window);
        s_Window = nullptr;
    }
    s_Width = 0;
    s_Height = 0;
}
