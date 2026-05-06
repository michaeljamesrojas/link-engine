#pragma once
#include "../engine/Scene.h"

class MenuScene : public Scene {
public:
    MenuScene();

    void OnEnter() override;
    void OnExit() override;
    void Update(float deltaTime) override;
    void Render() override;
};
