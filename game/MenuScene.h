#pragma once
#include "../engine/Scene.h"

class MenuScene : public Scene {
public:
    MenuScene();

    void OnEnter() override;
    void OnExit() override;

protected:
    void OnUpdate(float deltaTime) override;
    void OnRender() override;
};
