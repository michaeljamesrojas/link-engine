#include "engine/app/Application.h"
#include "engine/ecs/SceneManager.h"
#include "engine/ecs/Scene.h"
#include <memory>

int main(int argc, char* argv[]) {
    Application app("Link Engine", 1920, 1080);
    SceneManager::ChangeScene(std::make_unique<Scene>());
    app.Run();
    return 0;
}
