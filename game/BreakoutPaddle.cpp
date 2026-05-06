#include "BreakoutPaddle.h"
#include "../engine/Input.h"
#include "../engine/Renderer.h"

BreakoutPaddle::BreakoutPaddle(float startX, float startY, int windowWidth)
    : pos(startX, startY), winWidth(windowWidth) {}

void BreakoutPaddle::Update(float deltaTime) {
    if (Input::IsKeyDown(SDL_SCANCODE_LEFT) || Input::IsKeyDown(SDL_SCANCODE_A)) {
        pos.x -= SPEED * deltaTime;
    }
    if (Input::IsKeyDown(SDL_SCANCODE_RIGHT) || Input::IsKeyDown(SDL_SCANCODE_D)) {
        pos.x += SPEED * deltaTime;
    }

    // Clamp to screen bounds
    if (pos.x < 0) {
        pos.x = 0;
    }
    if (pos.x + WIDTH > winWidth) {
        pos.x = winWidth - WIDTH;
    }
}

void BreakoutPaddle::Render() {
    Renderer::SetDrawColor(200, 200, 255, 255); // Light blue paddle
    Renderer::DrawRect(static_cast<int>(pos.x), static_cast<int>(pos.y), WIDTH, HEIGHT);
}

FRect BreakoutPaddle::GetRect() const {
    return { pos.x, pos.y, static_cast<float>(WIDTH), static_cast<float>(HEIGHT) };
}
