#pragma once
#include "../engine/GameObject.h"
#include "../engine/Math.h"

class Ball : public GameObject {
public:
    Ball() = default;
    Ball(float startX, float startY, int windowWidth, int windowHeight);
    
    void Update(float deltaTime) override;
    void Render() override;
    
    FRect GetRect() const;
    void BounceOffPaddle(float newX);
    void Serve(bool toRight);
    
    bool IsOffScreenLeft() const;
    bool IsOffScreenRight() const;

private:
    Vector2 startPos;
    Vector2 pos;
    Vector2 vel;
    int winWidth;
    int winHeight;
    
    static const int SIZE = 15;
    static constexpr float SPEED = 300.0f;
};
