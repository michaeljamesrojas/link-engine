#include "Paddle.h"
#include "../engine/Input.h"
#include "../engine/Renderer.h"

Paddle::Paddle(float startX, float startY, SDL_Scancode up, SDL_Scancode down, int windowHeight)
    : pos(startX, startY), upKey(up), downKey(down), winHeight(windowHeight) {}

void Paddle::Update(float deltaTime) {
    if (Input::IsKeyDown(upKey)) pos.y -= SPEED * deltaTime;
    if (Input::IsKeyDown(downKey)) pos.y += SPEED * deltaTime;

    // Clamp
    if (pos.y < 0.0f) pos.y = 0.0f;
    if (pos.y > winHeight - HEIGHT) pos.y = static_cast<float>(winHeight - HEIGHT);
}

void Paddle::Render() {
    Renderer::SetDrawColor(255, 255, 255, 255);
    Renderer::DrawRect(static_cast<int>(pos.x), static_cast<int>(pos.y), WIDTH, HEIGHT);
}

FRect Paddle::GetRect() const {
    return { pos.x, pos.y, static_cast<float>(WIDTH), static_cast<float>(HEIGHT) };
}
