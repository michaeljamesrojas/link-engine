#include "engine/app/Application.h"
#include "engine/ecs/SceneManager.h"
#include "game/PongScene.h"
#include <memory>

int main(int argc, char* argv[]) {
    Application app("Link Engine", 1920, 1080);
    SceneManager::ChangeScene(std::make_unique<PongScene>());
    app.Run();
    return 0;
}
