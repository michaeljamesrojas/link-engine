#pragma once
#include "../engine/Scene.h"
#include "Paddle.h"
#include "Ball.h"

class PongScene : public Scene {
public:
    PongScene();

    void OnEnter() override;
    void OnExit() override;
    void Update(float deltaTime) override;
    void Render() override;

private:
    Paddle paddle1;
    Paddle paddle2;
    Ball ball;
    int score1, score2;
};
