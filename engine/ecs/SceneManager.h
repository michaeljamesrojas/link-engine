#pragma once
#include "Scene.h"
#include <memory>

class SceneManager {
public:
    static void ChangeScene(std::unique_ptr<Scene> newScene);
    static void ProcessPendingSceneChange();
    static void Update(float deltaTime);
    static void Render();
    static void CleanUp();
    static Scene* GetActiveScene();

private:
    static std::unique_ptr<Scene> s_CurrentScene;
    static std::unique_ptr<Scene> s_NextScene;
};
