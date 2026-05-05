#pragma once
#include "../engine/Application.h"

class PongApp : public Application {
public:
    PongApp();

protected:
    void OnUpdate(float deltaTime) override;
    void OnRender() override;

private:
    float paddle1Y, paddle2Y;
    float ballX, ballY, ballVelX, ballVelY;
    int score1, score2;
};
