#pragma once
#include "../engine/Application.h"
#include "Paddle.h"
#include "Ball.h"

class PongApp : public Application {
public:
    PongApp();

protected:
    void OnUpdate(float deltaTime) override;
    void OnRender() override;

private:
    Paddle paddle1;
    Paddle paddle2;
    Ball ball;
    int score1, score2;
};
