#pragma once

#include <cstdint>

struct Color {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    Color() : r(255), g(255), b(255), a(255) {}
    Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) : r(r), g(g), b(b), a(a) {}
};

enum class KeyCode {
    W, A, S, D,
    Up, Down, Left, Right,
    Return,
    Space,
    Escape
};

struct Vector2 {
    float x;
    float y;

    Vector2() : x(0.0f), y(0.0f) {}
    Vector2(float x, float y) : x(x), y(y) {}

    Vector2 operator+(const Vector2& other) const { return Vector2(x + other.x, y + other.y); }
    Vector2 operator-(const Vector2& other) const { return Vector2(x - other.x, y - other.y); }
    Vector2 operator*(float scalar) const { return Vector2(x * scalar, y * scalar); }
    Vector2& operator+=(const Vector2& other) { x += other.x; y += other.y; return *this; }
};

// Floating point rectangle for logical collision
struct FRect {
    float x, y, w, h;
};

class Math {
public:
    // Basic AABB overlap detection
    static bool CheckCollision(const FRect& a, const FRect& b) {
        return (a.x < b.x + b.w && 
                a.x + a.w > b.x && 
                a.y < b.y + b.h && 
                a.y + a.h > b.y);
    }
};
