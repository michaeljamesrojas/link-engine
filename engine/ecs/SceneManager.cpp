#include "SceneManager.h"

std::unique_ptr<Scene> SceneManager::s_CurrentScene = nullptr;
std::unique_ptr<Scene> SceneManager::s_NextScene = nullptr;

void SceneManager::ChangeScene(std::unique_ptr<Scene> newScene) {
    s_NextScene = std::move(newScene);
}

void SceneManager::ProcessPendingSceneChange() {
    if (!s_NextScene) return;

    if (s_CurrentScene)
        s_CurrentScene->OnExit();

    s_CurrentScene = std::move(s_NextScene);
    s_CurrentScene->OnEnter();
}

void SceneManager::Update(float deltaTime) {
    if (s_CurrentScene)
        s_CurrentScene->Update(deltaTime);
}

void SceneManager::Render() {
    if (s_CurrentScene) {
        s_CurrentScene->Render();
    }
}

void SceneManager::CleanUp() {
    if (s_CurrentScene) {
        s_CurrentScene->OnExit();
        s_CurrentScene.reset();
    }
}

Scene* SceneManager::GetActiveScene() {
    return s_CurrentScene.get();
}
