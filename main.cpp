#include "engine/Application.h"
#include "engine/SceneManager.h"
#include "game/MenuScene.h"
#include <memory>

int main(int argc, char* argv[]) {
    Application app("Pong - Managed by SceneManager", 800, 600);
    
    // Pass control of the game logic to SceneManager starting with the Menu
    SceneManager::ChangeScene(std::make_unique<MenuScene>());
    
    app.Run();
    return 0;
}
