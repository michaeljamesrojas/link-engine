#include "MenuScene.h"
#include "../engine/Renderer.h"
#include "../engine/Input.h"
#include "../engine/SceneManager.h"
#include "PongScene.h"

MenuScene::MenuScene() {}

void MenuScene::OnEnter() {
    Renderer::LoadFont("../assets/font.ttf", 32);
}

void MenuScene::OnExit() {
}

void MenuScene::OnUpdate(float deltaTime) {
    if (Input::IsKeyDown(SDL_SCANCODE_RETURN)) {
        SceneManager::ChangeScene(std::make_unique<PongScene>());
    }
}

void MenuScene::OnRender() {
    Renderer::SetDrawColor(255, 255, 255, 255);
    
    // Title
    Renderer::DrawText("PONG ENGINE", 220, 200);
    
    // Instructions
    Renderer::DrawText("Press ENTER to play", 120, 300);
}
