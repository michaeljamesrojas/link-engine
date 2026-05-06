#pragma once
#include "../engine/Scene.h"

class BreakoutScene : public Scene {
public:
    BreakoutScene();

    void OnEnter() override;
    void OnExit() override;

protected:
    void OnUpdate(float deltaTime) override;
    void OnRender() override;
};
