#pragma once

#include "Math.h"

class Input {
public:
    static void Init();
    static void Update();
    static bool IsKeyDown(KeyCode key);
    static bool WasQuitRequested();

private:
    static const unsigned char* s_KeyboardState;
    static bool s_QuitRequested;
};
