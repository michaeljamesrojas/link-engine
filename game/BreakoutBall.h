#pragma once
#include "../engine/GameObject.h"
#include "../engine/Math.h"
#include <SDL.h>

class BreakoutBall : public GameObject {
public:
    BreakoutBall(float startX, float startY, int windowWidth, int windowHeight);
    
    void Update(float deltaTime) override;
    void Render() override;
    
    FRect GetRect() const;
    void Serve();
    
    void InvertVelocityY();
    void InvertVelocityX();
    
    Vector2 GetVelocity() const { return vel; }
    void SetVelocity(Vector2 newVel) { vel = newVel; }
    
    bool IsOffScreenBottom() const;

private:
    Vector2 startPos;
    Vector2 pos;
    Vector2 vel;
    int winWidth;
    int winHeight;
    
    static const int SIZE = 15;
    static constexpr float SPEED = 350.0f;
};
