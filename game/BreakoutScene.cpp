#include "BreakoutScene.h"
#include "../engine/Renderer.h"
#include "Brick.h"
#include "BreakoutPaddle.h"
#include "BreakoutBall.h"
#include <iostream>

BreakoutScene::BreakoutScene() {
    std::cout << "BreakoutScene Created\n";
}

void BreakoutScene::OnEnter() {
    std::cout << "BreakoutScene Entered\n";

    // Grid configuration
    const int COLUMNS = 10;
    const int ROWS = 5;
    const float BRICK_WIDTH = 65.0f;
    const float BRICK_HEIGHT = 20.0f;
    const float SPACING = 5.0f;
    
    // Calculate starting X to center the grid on an 800-pixel wide screen
    float totalGridWidth = (COLUMNS * BRICK_WIDTH) + ((COLUMNS - 1) * SPACING);
    float startX = (800.0f - totalGridWidth) / 2.0f;
    float startY = 50.0f; // Offset from the top

    // Generate grid
    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLUMNS; ++col) {
            float x = startX + col * (BRICK_WIDTH + SPACING);
            float y = startY + row * (BRICK_HEIGHT + SPACING);
            AddGameObject(std::make_unique<Brick>(x, y, BRICK_WIDTH, BRICK_HEIGHT));
        }
    }

    // Spawn the Paddle at the bottom center of the screen
    float paddleStartX = (800.0f - 100.0f) / 2.0f; // Center of screen, paddle is 100px wide
    float paddleStartY = 550.0f; // Near the bottom
    AddGameObject(std::make_unique<BreakoutPaddle>(paddleStartX, paddleStartY, 800));

    // Spawn the Ball just above the paddle
    AddGameObject(std::make_unique<BreakoutBall>(paddleStartX + 42.0f, paddleStartY - 20.0f, 800, 600));
}

void BreakoutScene::OnExit() {
    std::cout << "BreakoutScene Exited\n";
}

void BreakoutScene::OnUpdate(float deltaTime) {
    // Basic test update
}

void BreakoutScene::OnRender() {
    // We don't need to Clear() here because Application::Run() already clears the screen each frame.
    // Calling Clear() here was erasing the Brick we just rendered!
}
