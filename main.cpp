#include "engine/Application.h"
#include "engine/SceneManager.h"
#include "game/PongScene.h"
#include <memory>

int main(int argc, char* argv[]) {
    Application app("Pong - Managed by SceneManager", 800, 600);
    
    // Pass control of the game logic to SceneManager
    SceneManager::ChangeScene(std::make_unique<PongScene>());
    
    app.Run();
    return 0;
}
