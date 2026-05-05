#pragma once
#include "../engine/Application.h"
#include "../engine/Math.h"

class PongApp : public Application {
public:
    PongApp();

protected:
    void OnUpdate(float deltaTime) override;
    void OnRender() override;

private:
    Vector2 paddle1Pos;
    Vector2 paddle2Pos;
    Vector2 ballPos;
    Vector2 ballVel;
    int score1, score2;
};
