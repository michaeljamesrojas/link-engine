#pragma once
#include "../engine/ecs/Scene.h"
#include "../engine/ecs/components/TransformComponent.h"
#include "../engine/ecs/components/RigidBodyComponent.h"
#include "../engine/ecs/components/BoxColliderComponent.h"

class PongScene : public Scene {
public:
    PongScene();

    void OnEnter() override;
    void OnExit() override;

protected:
    void OnUpdate(float deltaTime) override;
    void OnRender() override;

private:
    // Component pointers for game logic
    TransformComponent* pPaddle1Transform = nullptr;
    BoxColliderComponent* pPaddle1Collider = nullptr;

    TransformComponent* pPaddle2Transform = nullptr;
    BoxColliderComponent* pPaddle2Collider = nullptr;

    TransformComponent* pBallTransform = nullptr;
    RigidBodyComponent* pBallRigidBody = nullptr;
    BoxColliderComponent* pBallCollider = nullptr;

    int score1, score2;

    // Constants
    static const int WINDOW_WIDTH = 800;
    static const int WINDOW_HEIGHT = 600;
    static const int PADDLE_WIDTH = 15;
    static const int PADDLE_HEIGHT = 100;
    static const int BALL_SIZE = 15;
    static constexpr float PADDLE_SPEED = 300.0f;
    static constexpr float BALL_SPEED = 300.0f;
    static constexpr float PADDLE1_X = 20.0f;
    static constexpr float PADDLE2_X = WINDOW_WIDTH - PADDLE_WIDTH - 20.0f;
    static constexpr float PADDLE_START_Y = 250.0f;
    static constexpr float BALL_START_X = WINDOW_WIDTH / 2.0f - BALL_SIZE / 2.0f;
    static constexpr float BALL_START_Y = WINDOW_HEIGHT / 2.0f - BALL_SIZE / 2.0f;
};
