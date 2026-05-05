#include "engine/Application.h"
#include "engine/Renderer.h"
#include "engine/Input.h"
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

class PongApp : public Application {
public:
    PongApp() : Application("Pong", WINDOW_WIDTH, WINDOW_HEIGHT) {
        paddle1Y = PADDLE_START_Y;
        paddle2Y = PADDLE_START_Y;
        ballX = BALL_START_X;
        ballY = BALL_START_Y;
        ballVelX = BALL_SPEED;
        ballVelY = BALL_SPEED;
        score1 = 0;
        score2 = 0;
    }

protected:
    void OnUpdate(float deltaTime) override {
        // Player 1 controls (W/S)
        if (Input::IsKeyDown(SDL_SCANCODE_W)) paddle1Y -= PADDLE_SPEED * deltaTime;
        if (Input::IsKeyDown(SDL_SCANCODE_S)) paddle1Y += PADDLE_SPEED * deltaTime;

        // Player 2 controls (Up/Down)
        if (Input::IsKeyDown(SDL_SCANCODE_UP)) paddle2Y -= PADDLE_SPEED * deltaTime;
        if (Input::IsKeyDown(SDL_SCANCODE_DOWN)) paddle2Y += PADDLE_SPEED * deltaTime;

        // Clamp paddles
        if (paddle1Y < 0.0f) paddle1Y = 0.0f;
        if (paddle1Y > WINDOW_HEIGHT - PADDLE_HEIGHT) paddle1Y = static_cast<float>(WINDOW_HEIGHT - PADDLE_HEIGHT);
        if (paddle2Y < 0.0f) paddle2Y = 0.0f;
        if (paddle2Y > WINDOW_HEIGHT - PADDLE_HEIGHT) paddle2Y = static_cast<float>(WINDOW_HEIGHT - PADDLE_HEIGHT);

        // Update ball
        ballX += ballVelX * deltaTime;
        ballY += ballVelY * deltaTime;

        // Ball collision walls
        if (ballY < 0.0f) { ballY = 0.0f; ballVelY = -ballVelY; }
        if (ballY + BALL_SIZE > WINDOW_HEIGHT) { ballY = static_cast<float>(WINDOW_HEIGHT - BALL_SIZE); ballVelY = -ballVelY; }

        // Ball collision left paddle
        if (ballX < PADDLE1_X + PADDLE_WIDTH && ballX + BALL_SIZE > PADDLE1_X &&
            ballY + BALL_SIZE > paddle1Y && ballY < paddle1Y + PADDLE_HEIGHT) {
            ballX = static_cast<float>(PADDLE1_X + PADDLE_WIDTH); 
            ballVelX = -ballVelX;
        }
        
        // Ball collision right paddle
        if (ballX + BALL_SIZE > PADDLE2_X && ballX < PADDLE2_X + PADDLE_WIDTH &&
            ballY + BALL_SIZE > paddle2Y && ballY < paddle2Y + PADDLE_HEIGHT) {
            ballX = static_cast<float>(PADDLE2_X - BALL_SIZE); 
            ballVelX = -ballVelX;
        }

        // Scoring
        if (ballX < 0.0f) {
            score2++;
            std::cout << "Player 2 Scores! Score: P1 " << score1 << " - " << score2 << " P2\n";
            ballX = BALL_START_X; ballY = BALL_START_Y; ballVelX = BALL_SPEED;
        } else if (ballX > WINDOW_WIDTH) {
            score1++;
            std::cout << "Player 1 Scores! Score: P1 " << score1 << " - " << score2 << " P2\n";
            ballX = BALL_START_X; ballY = BALL_START_Y; ballVelX = -BALL_SPEED;
        }
    }

    void OnRender() override {
        Renderer::SetDrawColor(255, 255, 255, 255);
        Renderer::DrawRect(PADDLE1_X, static_cast<int>(paddle1Y), PADDLE_WIDTH, PADDLE_HEIGHT);
        Renderer::DrawRect(PADDLE2_X, static_cast<int>(paddle2Y), PADDLE_WIDTH, PADDLE_HEIGHT);
        Renderer::DrawRect(static_cast<int>(ballX), static_cast<int>(ballY), BALL_SIZE, BALL_SIZE);
    }

private:
    float paddle1Y, paddle2Y;
    float ballX, ballY, ballVelX, ballVelY;
    int score1, score2;
};

int main(int argc, char* argv[]) {
    PongApp app;
    app.Run();
    return 0;
}
