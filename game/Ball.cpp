#include "Ball.h"
#include "../engine/Renderer.h"
#include "../engine/Audio.h"

Ball::Ball(float startX, float startY, int windowWidth, int windowHeight)
    : startPos(startX, startY), pos(startX, startY), winWidth(windowWidth), winHeight(windowHeight) {
    vel = Vector2(SPEED, SPEED);
}

void Ball::Update(float deltaTime) {
    pos += vel * deltaTime;

    // Top and bottom wall collisions
    if (pos.y < 0.0f) { 
        pos.y = 0.0f; 
        vel.y = -vel.y; 
        Audio::PlaySound("bounce");
    }
    if (pos.y + SIZE > winHeight) { 
        pos.y = static_cast<float>(winHeight - SIZE); 
        vel.y = -vel.y; 
        Audio::PlaySound("bounce");
    }
}

void Ball::Render() {
    Renderer::SetDrawColor(255, 255, 255, 255);
    Renderer::DrawRect(static_cast<int>(pos.x), static_cast<int>(pos.y), SIZE, SIZE);
}

FRect Ball::GetRect() const {
    return { pos.x, pos.y, static_cast<float>(SIZE), static_cast<float>(SIZE) };
}

void Ball::BounceOffPaddle(float newX) {
    pos.x = newX;
    vel.x = -vel.x;
}

void Ball::Serve(bool toRight) {
    pos = startPos;
    vel = Vector2(toRight ? SPEED : -SPEED, SPEED);
}

bool Ball::IsOffScreenLeft() const {
    return pos.x < 0.0f;
}

bool Ball::IsOffScreenRight() const {
    return pos.x > winWidth;
}
