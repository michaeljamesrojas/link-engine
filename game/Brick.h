#pragma once
#include "../engine/GameObject.h"
#include "../engine/Math.h"
#include <SDL.h>

class Brick : public GameObject {
public:
    Brick(float x, float y, float width, float height);

    void Update(float deltaTime) override;
    void Render() override;

    // Getters for collision
    Vector2 GetPosition() const { return m_Position; }
    Vector2 GetSize() const { return m_Size; }

private:
    Vector2 m_Position;
    Vector2 m_Size;
    SDL_Color m_Color;
};
