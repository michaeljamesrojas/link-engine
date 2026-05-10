#pragma once

#include <string>
#include <json.hpp>

class Component;
class GameObject;
class Scene;

class Serializer {
public:
    static nlohmann::json SerializeComponent(Component* component);
    static void DeserializeComponent(const nlohmann::json& json, Component* component);

    static nlohmann::json SerializeGameObject(GameObject* object);
    static void DeserializeGameObject(const nlohmann::json& json, GameObject* object);

    static nlohmann::json SerializeScene(Scene* scene);
    static void DeserializeScene(const nlohmann::json& json, Scene* scene);

    static bool SaveScene(Scene* scene, const std::string& filePath);
    static bool LoadScene(Scene* scene, const std::string& filePath);

    static bool CreateProject(const std::string& directory, const std::string& name);
    static bool SaveProject();
    static bool LoadProject(const std::string& filePath);
};
