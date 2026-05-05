#include "PongScene.h"
#include "../engine/Renderer.h"
#include "../engine/Math.h"
#include "../engine/Audio.h"
#include <iostream>
#include <string>

// Constants
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const int PADDLE_WIDTH = 15;
const int PADDLE1_X = 20;
const int PADDLE2_X = WINDOW_WIDTH - PADDLE_WIDTH - 20;
const float PADDLE_START_Y = 250.0f;
const int BALL_SIZE = 15;
const float BALL_START_X = WINDOW_WIDTH / 2.0f - BALL_SIZE / 2.0f;
const float BALL_START_Y = WINDOW_HEIGHT / 2.0f - BALL_SIZE / 2.0f;

PongScene::PongScene() {
    paddle1 = Paddle(PADDLE1_X, PADDLE_START_Y, SDL_SCANCODE_W, SDL_SCANCODE_S, WINDOW_HEIGHT);
    paddle2 = Paddle(PADDLE2_X, PADDLE_START_Y, SDL_SCANCODE_UP, SDL_SCANCODE_DOWN, WINDOW_HEIGHT);
    ball = Ball(BALL_START_X, BALL_START_Y, WINDOW_WIDTH, WINDOW_HEIGHT);
    score1 = 0;
    score2 = 0;
}

void PongScene::OnEnter() {
    Renderer::LoadFont("../assets/font.ttf", 48);
    Audio::LoadSound("bounce", "../assets/bounce.wav");
    Audio::LoadSound("score", "../assets/score.wav");
}

void PongScene::OnExit() {
    // Cleanup if supported
}

void PongScene::Update(float deltaTime) {
    paddle1.Update(deltaTime);
    paddle2.Update(deltaTime);
    ball.Update(deltaTime);

    FRect ballRect = ball.GetRect();
    FRect p1Rect = paddle1.GetRect();
    FRect p2Rect = paddle2.GetRect();

    // Ball collision left paddle
    if (Math::CheckCollision(ballRect, p1Rect)) {
        ball.BounceOffPaddle(p1Rect.x + p1Rect.w);
        Audio::PlaySound("bounce");
    }
    
    // Ball collision right paddle
    if (Math::CheckCollision(ballRect, p2Rect)) {
        ball.BounceOffPaddle(p2Rect.x - ballRect.w);
        Audio::PlaySound("bounce");
    }

    // Scoring
    if (ball.IsOffScreenLeft()) {
        score2++;
        Audio::PlaySound("score");
        ball.Serve(true);
    } else if (ball.IsOffScreenRight()) {
        score1++;
        Audio::PlaySound("score");
        ball.Serve(false);
    }
}

void PongScene::Render() {
    Renderer::SetDrawColor(255, 255, 255, 255);
    
    // Draw scores
    std::string s1 = std::to_string(score1);
    std::string s2 = std::to_string(score2);
    Renderer::DrawText(s1.c_str(), WINDOW_WIDTH / 4 - 20, 50);
    Renderer::DrawText(s2.c_str(), WINDOW_WIDTH * 3 / 4 - 20, 50);

    paddle1.Render();
    paddle2.Render();
    ball.Render();
}
