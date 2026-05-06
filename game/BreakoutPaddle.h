#pragma once
#include "../engine/GameObject.h"
#include "../engine/Math.h"
#include <SDL.h>

class BreakoutPaddle : public GameObject {
public:
    BreakoutPaddle(float startX, float startY, int windowWidth);
    
    void Update(float deltaTime) override;
    void Render() override;
    
    FRect GetRect() const;

private:
    Vector2 pos;
    int winWidth;
    
    static const int WIDTH = 100;
    static const int HEIGHT = 15;
    static constexpr float SPEED = 400.0f;
};
