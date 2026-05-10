#pragma once

#include "../shared/Math.h"

class Input {
public:
    static void Init();
    static void Update();
    static bool IsKeyDown(KeyCode key);

private:
    static const unsigned char* s_KeyboardState;
};
