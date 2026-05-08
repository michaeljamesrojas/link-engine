#include "Input.h"
#include <imgui.h>
#include <imgui_impl_sdl2.h>

const Uint8* Input::s_KeyboardState = nullptr;
bool Input::s_QuitRequested = false;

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

bool Input::IsKeyDown(SDL_Scancode key) {
    if (s_KeyboardState) {
        return s_KeyboardState[key] == 1;
    }
    return false;
}

bool Input::WasQuitRequested() {
    return s_QuitRequested;
}
