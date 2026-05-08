#include "Input.h"
#include <SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl2.h>

const unsigned char* Input::s_KeyboardState = nullptr;
bool Input::s_QuitRequested = false;

static SDL_Scancode ToSDLScancode(KeyCode key)
{
    switch (key)
    {
        case KeyCode::W:      return SDL_SCANCODE_W;
        case KeyCode::A:      return SDL_SCANCODE_A;
        case KeyCode::S:      return SDL_SCANCODE_S;
        case KeyCode::D:      return SDL_SCANCODE_D;
        case KeyCode::Up:     return SDL_SCANCODE_UP;
        case KeyCode::Down:   return SDL_SCANCODE_DOWN;
        case KeyCode::Left:   return SDL_SCANCODE_LEFT;
        case KeyCode::Right:  return SDL_SCANCODE_RIGHT;
        case KeyCode::Return: return SDL_SCANCODE_RETURN;
        case KeyCode::Space:  return SDL_SCANCODE_SPACE;
        case KeyCode::Escape: return SDL_SCANCODE_ESCAPE;
        default:              return SDL_SCANCODE_UNKNOWN;
    }
}

void Input::Init() {
    s_KeyboardState = SDL_GetKeyboardState(NULL);
    s_QuitRequested = false;
}

void Input::Update() {
    SDL_Event event;
    s_QuitRequested = false;

    while (SDL_PollEvent(&event)) {
        if (ImGui::GetCurrentContext()) {
            ImGui_ImplSDL2_ProcessEvent(&event);
        }

        if (event.type == SDL_QUIT) {
            s_QuitRequested = true;
        }
    }

    // The keyboard state pointer is valid for the whole lifetime of the application,
    // but we update it here just to be explicit that it's tied to event polling.
    s_KeyboardState = SDL_GetKeyboardState(NULL);
}

bool Input::IsKeyDown(KeyCode key) {
    if (s_KeyboardState) {
        return s_KeyboardState[ToSDLScancode(key)] == 1;
    }
    return false;
}

bool Input::WasQuitRequested() {
    return s_QuitRequested;
}
