#include "BreakoutBall.h"
#include "../engine/Renderer.h"
#include <cmath>

BreakoutBall::BreakoutBall(float startX, float startY, int windowWidth, int windowHeight)
    : startPos(startX, startY), pos(startX, startY), winWidth(windowWidth), winHeight(windowHeight) {
    Serve();
}

void BreakoutBall::Serve() {
    pos = startPos;
    // Initial serve direction: down and slightly right
    vel = Vector2(0.5f, 1.0f);
    float length = std::sqrt(vel.x * vel.x + vel.y * vel.y);
    vel.x = (vel.x / length) * SPEED;
    vel.y = (vel.y / length) * SPEED;
}

void BreakoutBall::Update(float deltaTime) {
    pos.x += vel.x * deltaTime;
    pos.y += vel.y * deltaTime;

    // Bounce off left and right walls
    if (pos.x <= 0) {
        pos.x = 0;
        vel.x = -vel.x;
    } else if (pos.x + SIZE >= winWidth) {
        pos.x = winWidth - SIZE;
        vel.x = -vel.x;
    }

    // Bounce off top wall
    if (pos.y <= 0) {
        pos.y = 0;
        vel.y = -vel.y;
    }
}

void BreakoutBall::Render() {
    Renderer::SetDrawColor(255, 255, 255, 255); // White ball
    Renderer::DrawRect(static_cast<int>(pos.x), static_cast<int>(pos.y), SIZE, SIZE);
}

FRect BreakoutBall::GetRect() const {
    return { pos.x, pos.y, static_cast<float>(SIZE), static_cast<float>(SIZE) };
}

void BreakoutBall::InvertVelocityY() {
    vel.y = -vel.y;
}

void BreakoutBall::InvertVelocityX() {
    vel.x = -vel.x;
}

bool BreakoutBall::IsOffScreenBottom() const {
    return pos.y > winHeight;
}
