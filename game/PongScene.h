#pragma once
#include "../engine/Scene.h"
#include "Paddle.h"
#include "Ball.h"

class PongScene : public Scene {
public:
    PongScene();

    void OnEnter() override;
    void OnExit() override;

protected:
    void OnUpdate(float deltaTime) override;
    void OnRender() override;

private:
    Paddle* pPaddle1 = nullptr;
    Paddle* pPaddle2 = nullptr;
    Ball* pBall = nullptr;
    int score1, score2;
};
