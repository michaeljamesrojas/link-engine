#include "engine/Application.h"
#include "engine/SceneManager.h"
#include "game/MenuScene.h"
#include "game/BreakoutScene.h"
#include <memory>
#include <iostream>
#include <imgui.h>

int main(int argc, char* argv[]) {
    // Step 7.1 verification: Dear ImGui headers found and linked
    std::cout << "Dear ImGui version: " << IMGUI_VERSION << std::endl;

    Application app("Link Engine", 800, 600);
    
    // Pass control of the game logic to SceneManager starting with the Menu
    SceneManager::ChangeScene(std::make_unique<BreakoutScene>());
    
    app.Run();
    return 0;
}
