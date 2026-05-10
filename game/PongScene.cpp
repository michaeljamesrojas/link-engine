#include "PongScene.h"
#include "../engine/ecs/GameObject.h"
#include "../engine/rendering/Renderer.h"
#include "../engine/platform/Input.h"
#include "../engine/shared/Math.h"
#include "../engine/platform/Audio.h"
#include "../engine/ecs/components/BoxRendererComponent.h"
#include <string>

PongScene::PongScene() {
    score1 = 0;
    score2 = 0;
}

void PongScene::OnEnter() {
    Renderer::LoadFont("../assets/font.ttf", 48);
    Audio::LoadSound("bounce", "../assets/bounce.wav");
    Audio::LoadSound("score", "../assets/score.wav");

    Color white = { 255, 255, 255, 255 };

    // Paddle 1
    auto paddle1 = std::make_unique<GameObject>();
    paddle1->name = "Paddle 1";
    paddle1->GetTransform()->position = Vector2(PADDLE1_X, PADDLE_START_Y);
    paddle1->AddComponent<BoxRendererComponent>(PADDLE_WIDTH, PADDLE_HEIGHT, white);
    pPaddle1Collider = paddle1->AddComponent<BoxColliderComponent>(PADDLE_WIDTH, PADDLE_HEIGHT);
    pPaddle1Transform = paddle1->GetTransform();
    AddGameObject(std::move(paddle1));

    // Paddle 2
    auto paddle2 = std::make_unique<GameObject>();
    paddle2->name = "Paddle 2";
    paddle2->GetTransform()->position = Vector2(PADDLE2_X, PADDLE_START_Y);
    paddle2->AddComponent<BoxRendererComponent>(PADDLE_WIDTH, PADDLE_HEIGHT, white);
    pPaddle2Collider = paddle2->AddComponent<BoxColliderComponent>(PADDLE_WIDTH, PADDLE_HEIGHT);
    pPaddle2Transform = paddle2->GetTransform();
    AddGameObject(std::move(paddle2));

    // Ball
    auto ball = std::make_unique<GameObject>();
    ball->name = "Ball";
    ball->GetTransform()->position = Vector2(BALL_START_X, BALL_START_Y);
    ball->AddComponent<BoxRendererComponent>(BALL_SIZE, BALL_SIZE, white);
    pBallCollider = ball->AddComponent<BoxColliderComponent>(BALL_SIZE, BALL_SIZE);
    pBallRigidBody = ball->AddComponent<RigidBodyComponent>(BALL_SPEED, BALL_SPEED);
    pBallTransform = ball->GetTransform();
    AddGameObject(std::move(ball));
}

void PongScene::OnExit() {
}

void PongScene::OnUpdate(float deltaTime) {
    if (!pBallTransform || !pPaddle1Transform || !pPaddle2Transform) return;

    // --- Paddle 1 input (W/S) ---
    if (Input::IsKeyDown(KeyCode::W))
        pPaddle1Transform->position.y -= PADDLE_SPEED * deltaTime;
    if (Input::IsKeyDown(KeyCode::S))
        pPaddle1Transform->position.y += PADDLE_SPEED * deltaTime;

    // Clamp paddle 1
    if (pPaddle1Transform->position.y < 0.0f)
        pPaddle1Transform->position.y = 0.0f;
    if (pPaddle1Transform->position.y > WINDOW_HEIGHT - PADDLE_HEIGHT)
        pPaddle1Transform->position.y = static_cast<float>(WINDOW_HEIGHT - PADDLE_HEIGHT);

    // --- Paddle 2 input (Up/Down) ---
    if (Input::IsKeyDown(KeyCode::Up))
        pPaddle2Transform->position.y -= PADDLE_SPEED * deltaTime;
    if (Input::IsKeyDown(KeyCode::Down))
        pPaddle2Transform->position.y += PADDLE_SPEED * deltaTime;

    // Clamp paddle 2
    if (pPaddle2Transform->position.y < 0.0f)
        pPaddle2Transform->position.y = 0.0f;
    if (pPaddle2Transform->position.y > WINDOW_HEIGHT - PADDLE_HEIGHT)
        pPaddle2Transform->position.y = static_cast<float>(WINDOW_HEIGHT - PADDLE_HEIGHT);

    // --- Ball wall bounces (top/bottom) ---
    if (pBallTransform->position.y < 0.0f) {
        pBallTransform->position.y = 0.0f;
        pBallRigidBody->velocity.y = -pBallRigidBody->velocity.y;
        Audio::PlaySound("bounce");
    }
    if (pBallTransform->position.y + BALL_SIZE > WINDOW_HEIGHT) {
        pBallTransform->position.y = static_cast<float>(WINDOW_HEIGHT - BALL_SIZE);
        pBallRigidBody->velocity.y = -pBallRigidBody->velocity.y;
        Audio::PlaySound("bounce");
    }

    // --- Ball vs paddle collisions ---
    FRect ballRect = { pBallTransform->position.x, pBallTransform->position.y, static_cast<float>(pBallCollider->width), static_cast<float>(pBallCollider->height) };
    FRect p1Rect = { pPaddle1Transform->position.x, pPaddle1Transform->position.y, static_cast<float>(pPaddle1Collider->width), static_cast<float>(pPaddle1Collider->height) };
    FRect p2Rect = { pPaddle2Transform->position.x, pPaddle2Transform->position.y, static_cast<float>(pPaddle2Collider->width), static_cast<float>(pPaddle2Collider->height) };

    if (Math::CheckCollision(ballRect, p1Rect)) {
        pBallTransform->position.x = p1Rect.x + p1Rect.w;
        pBallRigidBody->velocity.x = -pBallRigidBody->velocity.x;
        Audio::PlaySound("bounce");
    }

    if (Math::CheckCollision(ballRect, p2Rect)) {
        pBallTransform->position.x = p2Rect.x - BALL_SIZE;
        pBallRigidBody->velocity.x = -pBallRigidBody->velocity.x;
        Audio::PlaySound("bounce");
    }

    // --- Scoring ---
    if (pBallTransform->position.x < 0.0f) {
        score2++;
        Audio::PlaySound("score");
        pBallTransform->position = Vector2(BALL_START_X, BALL_START_Y);
        pBallRigidBody->velocity = Vector2(BALL_SPEED, BALL_SPEED);
    } else if (pBallTransform->position.x > WINDOW_WIDTH) {
        score1++;
        Audio::PlaySound("score");
        pBallTransform->position = Vector2(BALL_START_X, BALL_START_Y);
        pBallRigidBody->velocity = Vector2(-BALL_SPEED, BALL_SPEED);
    }
}

void PongScene::OnRender() {
    Renderer::SetDrawColor(255, 255, 255, 255);

    std::string s1 = std::to_string(score1);
    std::string s2 = std::to_string(score2);
    Renderer::DrawText(s1.c_str(), WINDOW_WIDTH / 4 - 20, 50);
    Renderer::DrawText(s2.c_str(), WINDOW_WIDTH * 3 / 4 - 20, 50);
}
