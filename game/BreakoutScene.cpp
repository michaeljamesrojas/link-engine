#include "BreakoutScene.h"
#include "../engine/Renderer.h"
#include "Brick.h"
#include <iostream>

BreakoutScene::BreakoutScene() {
    std::cout << "BreakoutScene Created\n";
}

void BreakoutScene::OnEnter() {
    std::cout << "BreakoutScene Entered\n";

    // Test: Create a single brick in the middle of the screen
    AddGameObject(std::make_unique<Brick>(350.0f, 150.0f, 100.0f, 30.0f));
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
