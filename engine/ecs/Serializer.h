#pragma once

#include <json.hpp>

class Component;
class GameObject;

class Serializer {
public:
    static nlohmann::json SerializeComponent(Component* component);
    static void DeserializeComponent(const nlohmann::json& json, Component* component);

    static nlohmann::json SerializeGameObject(GameObject* object);
    static void DeserializeGameObject(const nlohmann::json& json, GameObject* object);
};
