#include "Pong.h"
#include "../engine/Renderer.h"
#include "../engine/Input.h"
#include <iostream>
#include <SDL.h>

// Constants
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const int PADDLE_WIDTH = 15;
const int PADDLE_HEIGHT = 100;
const int PADDLE1_X = 20;
const int PADDLE2_X = WINDOW_WIDTH - PADDLE_WIDTH - 20;
const float PADDLE_START_Y = 250.0f;
const float PADDLE_SPEED = 300.0f;
const int BALL_SIZE = 15;
const float BALL_START_X = WINDOW_WIDTH / 2.0f - BALL_SIZE / 2.0f;
const float BALL_START_Y = WINDOW_HEIGHT / 2.0f - BALL_SIZE / 2.0f;
const float BALL_SPEED = 300.0f;

PongApp::PongApp() : Application("Pong", WINDOW_WIDTH, WINDOW_HEIGHT) {
    paddle1Pos = Vector2(PADDLE1_X, PADDLE_START_Y);
    paddle2Pos = Vector2(PADDLE2_X, PADDLE_START_Y);
    ballPos = Vector2(BALL_START_X, BALL_START_Y);
    ballVel = Vector2(BALL_SPEED, BALL_SPEED);
    score1 = 0;
    score2 = 0;
}

void PongApp::OnUpdate(float deltaTime) {
    // Player 1 controls (W/S)
    if (Input::IsKeyDown(SDL_SCANCODE_W)) paddle1Pos.y -= PADDLE_SPEED * deltaTime;
    if (Input::IsKeyDown(SDL_SCANCODE_S)) paddle1Pos.y += PADDLE_SPEED * deltaTime;

    // Player 2 controls (Up/Down)
    if (Input::IsKeyDown(SDL_SCANCODE_UP)) paddle2Pos.y -= PADDLE_SPEED * deltaTime;
    if (Input::IsKeyDown(SDL_SCANCODE_DOWN)) paddle2Pos.y += PADDLE_SPEED * deltaTime;

    // Clamp paddles
    if (paddle1Pos.y < 0.0f) paddle1Pos.y = 0.0f;
    if (paddle1Pos.y > WINDOW_HEIGHT - PADDLE_HEIGHT) paddle1Pos.y = static_cast<float>(WINDOW_HEIGHT - PADDLE_HEIGHT);
    if (paddle2Pos.y < 0.0f) paddle2Pos.y = 0.0f;
    if (paddle2Pos.y > WINDOW_HEIGHT - PADDLE_HEIGHT) paddle2Pos.y = static_cast<float>(WINDOW_HEIGHT - PADDLE_HEIGHT);

    // Update ball
    ballPos += ballVel * deltaTime;

    // Ball collision walls
    if (ballPos.y < 0.0f) { ballPos.y = 0.0f; ballVel.y = -ballVel.y; }
    if (ballPos.y + BALL_SIZE > WINDOW_HEIGHT) { ballPos.y = static_cast<float>(WINDOW_HEIGHT - BALL_SIZE); ballVel.y = -ballVel.y; }

    FRect ballRect = { ballPos.x, ballPos.y, static_cast<float>(BALL_SIZE), static_cast<float>(BALL_SIZE) };
    FRect p1Rect = { paddle1Pos.x, paddle1Pos.y, static_cast<float>(PADDLE_WIDTH), static_cast<float>(PADDLE_HEIGHT) };
    FRect p2Rect = { paddle2Pos.x, paddle2Pos.y, static_cast<float>(PADDLE_WIDTH), static_cast<float>(PADDLE_HEIGHT) };

    // Ball collision left paddle
    if (Math::CheckCollision(ballRect, p1Rect)) {
        ballPos.x = paddle1Pos.x + PADDLE_WIDTH; 
        ballVel.x = -ballVel.x;
    }
    
    // Ball collision right paddle
    if (Math::CheckCollision(ballRect, p2Rect)) {
        ballPos.x = paddle2Pos.x - BALL_SIZE; 
        ballVel.x = -ballVel.x;
    }

    // Scoring
    if (ballPos.x < 0.0f) {
        score2++;
        std::cout << "Player 2 Scores! Score: P1 " << score1 << " - " << score2 << " P2\n";
        ballPos = Vector2(BALL_START_X, BALL_START_Y); ballVel = Vector2(BALL_SPEED, BALL_SPEED);
    } else if (ballPos.x > WINDOW_WIDTH) {
        score1++;
        std::cout << "Player 1 Scores! Score: P1 " << score1 << " - " << score2 << " P2\n";
        ballPos = Vector2(BALL_START_X, BALL_START_Y); ballVel = Vector2(-BALL_SPEED, BALL_SPEED);
    }
}

void PongApp::OnRender() {
    Renderer::SetDrawColor(255, 255, 255, 255);
    Renderer::DrawRect(static_cast<int>(paddle1Pos.x), static_cast<int>(paddle1Pos.y), PADDLE_WIDTH, PADDLE_HEIGHT);
    Renderer::DrawRect(static_cast<int>(paddle2Pos.x), static_cast<int>(paddle2Pos.y), PADDLE_WIDTH, PADDLE_HEIGHT);
    Renderer::DrawRect(static_cast<int>(ballPos.x), static_cast<int>(ballPos.y), BALL_SIZE, BALL_SIZE);
}
