#pragma once

#include <string>
#include <vector>

// Supported property types for editor inspection
enum class PropertyType {
    Float,
    Int,
    Vector2,
    Color
};

// Metadata describing a single editable property on a component
struct PropertyDescriptor {
    std::string name;
    PropertyType type;
    void* data;  // Non-owning pointer to the actual field
};

using PropertyList = std::vector<PropertyDescriptor>;

// ── Macros for concise property registration ──
// Usage in external reflection bindings (Reflection.cpp):
//   Register<TransformComponent>([](TransformComponent* t) {
//       PropertyList props;
//       PROPERTY(props, Vector2, t->position);
//       return props;
//   });
//
// PROPERTY_NAMED allows a custom display name for the editor.

#define PROPERTY_EXTRACT_NAME(expr) (strrchr(#expr, '>') ? strrchr(#expr, '>') + 1 : #expr)

#define PROPERTY(list, propType, field) \
    (list).push_back({ PROPERTY_EXTRACT_NAME(field), PropertyType::propType, static_cast<void*>(&(field)) })

#define PROPERTY_NAMED(list, propType, displayName, field) \
    (list).push_back({ displayName, PropertyType::propType, static_cast<void*>(&(field)) })
