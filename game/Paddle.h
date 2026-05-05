#pragma once
#include "../engine/GameObject.h"
#include "../engine/Math.h"
#include <SDL.h>

class Paddle : public GameObject {
public:
    Paddle() = default;
    Paddle(float startX, float startY, SDL_Scancode up, SDL_Scancode down, int windowHeight);
    
    void Update(float deltaTime) override;
    void Render() override;
    
    FRect GetRect() const;

private:
    Vector2 pos;
    SDL_Scancode upKey;
    SDL_Scancode downKey;
    int winHeight;
    
    static const int WIDTH = 15;
    static const int HEIGHT = 100;
    static constexpr float SPEED = 300.0f;
};
