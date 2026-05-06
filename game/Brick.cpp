#include "Brick.h"
#include "../engine/Renderer.h"

Brick::Brick(float x, float y, float width, float height)
    : m_Position(x, y), m_Size(width, height) {
    // Default brick color to a nice red/orange
    m_Color = { 220, 50, 50, 255 };
}

void Brick::Update(float deltaTime) {
    // Static objects like bricks don't usually move, so Update is empty for now.
}

void Brick::Render() {
    Renderer::SetDrawColor(m_Color.r, m_Color.g, m_Color.b, m_Color.a);
    Renderer::DrawRect(static_cast<int>(m_Position.x), static_cast<int>(m_Position.y), 
                       static_cast<int>(m_Size.x), static_cast<int>(m_Size.y));
}
