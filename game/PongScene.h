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
    Paddle* pPaddle1 = nullptr;
    Paddle* pPaddle2 = nullptr;
    Ball* pBall = nullptr;
    int score1, score2;
};
