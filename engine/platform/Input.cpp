#include "Input.h"
#include <SDL.h>

const unsigned char* Input::s_KeyboardState = nullptr;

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
}

void Input::Update() {
    s_KeyboardState = SDL_GetKeyboardState(NULL);
}

bool Input::IsKeyDown(KeyCode key) {
    if (s_KeyboardState) {
        return s_KeyboardState[ToSDLScancode(key)] == 1;
    }
    return false;
}
