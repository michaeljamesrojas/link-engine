#include "Serializer.h"
#include "Component.h"
#include "GameObject.h"
#include "Scene.h"
#include "ComponentRegistry.h"
#include "../app/Project.h"
#include "../reflection/Reflection.h"
#include "../shared/Math.h"

#include <fstream>
#include <filesystem>

using json = nlohmann::json;

static json SerializeProperty(const PropertyDescriptor& prop)
{
    switch (prop.type) {
    case PropertyType::Float:
        return *static_cast<float*>(prop.data);
    case PropertyType::Int:
        return *static_cast<int*>(prop.data);
    case PropertyType::Vector2: {
        auto* v = static_cast<Vector2*>(prop.data);
        return json{ {"x", v->x}, {"y", v->y} };
    }
    case PropertyType::Color: {
        auto* c = static_cast<Color*>(prop.data);
        return json{ {"r", c->r}, {"g", c->g}, {"b", c->b}, {"a", c->a} };
    }
    }
    return {};
}

static void DeserializeProperty(const json& j, const PropertyDescriptor& prop)
{
    switch (prop.type) {
    case PropertyType::Float:
        *static_cast<float*>(prop.data) = j.get<float>();
        break;
    case PropertyType::Int:
        *static_cast<int*>(prop.data) = j.get<int>();
        break;
    case PropertyType::Vector2: {
        auto* v = static_cast<Vector2*>(prop.data);
        v->x = j["x"].get<float>();
        v->y = j["y"].get<float>();
        break;
    }
    case PropertyType::Color: {
        auto* c = static_cast<Color*>(prop.data);
        c->r = j["r"].get<uint8_t>();
        c->g = j["g"].get<uint8_t>();
        c->b = j["b"].get<uint8_t>();
        c->a = j["a"].get<uint8_t>();
        break;
    }
    }
}

json Serializer::SerializeComponent(Component* component)
{
    json result;
    result["type"] = ComponentRegistry::GetTypeName(component);

    json props;
    for (const auto& prop : Reflection::GetProperties(component))
        props[prop.name] = SerializeProperty(prop);

    result["properties"] = props;
    return result;
}

void Serializer::DeserializeComponent(const json& j, Component* component)
{
    if (!j.contains("properties"))
        return;

    const auto& props = j["properties"];
    for (auto& prop : Reflection::GetProperties(component)) {
        if (props.contains(prop.name))
            DeserializeProperty(props[prop.name], prop);
    }
}

json Serializer::SerializeGameObject(GameObject* object)
{
    json result;
    result["name"] = object->name;

    json components = json::array();
    for (const auto& comp : object->GetComponents())
        components.push_back(SerializeComponent(comp.get()));

    result["components"] = components;
    return result;
}

void Serializer::DeserializeGameObject(const json& j, GameObject* object)
{
    if (j.contains("name"))
        object->name = j["name"].get<std::string>();

    if (!j.contains("components"))
        return;

    for (const auto& compJson : j["components"]) {
        const auto& typeName = compJson["type"].get<std::string>();

        if (typeName == "TransformComponent") {
            DeserializeComponent(compJson, object->GetTransform());
            continue;
        }

        Component* comp = ComponentRegistry::Create(typeName, object);
        if (comp)
            DeserializeComponent(compJson, comp);
    }
}

json Serializer::SerializeScene(Scene* scene)
{
    json result;
    result["gameObjects"] = json::array();

    for (const auto& obj : scene->GetGameObjects())
        result["gameObjects"].push_back(SerializeGameObject(obj.get()));

    return result;
}

void Serializer::DeserializeScene(const json& j, Scene* scene)
{
    if (!j.contains("gameObjects"))
        return;

    for (const auto& objJson : j["gameObjects"]) {
        auto obj = std::make_unique<GameObject>();
        DeserializeGameObject(objJson, obj.get());
        scene->AddGameObject(std::move(obj));
    }
}

bool Serializer::SaveScene(Scene* scene, const std::string& filePath)
{
    std::ofstream file(filePath);
    if (!file.is_open())
        return false;

    file << SerializeScene(scene).dump(2);
    return true;
}

bool Serializer::LoadScene(Scene* scene, const std::string& filePath)
{
    std::ifstream file(filePath);
    if (!file.is_open())
        return false;

    json j = json::parse(file, nullptr, false);
    if (j.is_discarded())
        return false;

    DeserializeScene(j, scene);
    return true;
}

bool Serializer::CreateProject(const std::string& directory, const std::string& name)
{
    namespace fs = std::filesystem;

    fs::path scenesDir = fs::path(directory) / "scenes";
    if (!fs::exists(scenesDir))
        fs::create_directories(scenesDir);

    Project::SetName(name);
    Project::SetDirectory(directory);
    Project::SetDefaultScene("");

    return SaveProject();
}

bool Serializer::SaveProject()
{
    if (!Project::IsOpen())
        return false;

    json j;
    j["name"] = Project::GetName();
    j["engineVersion"] = "1.0";
    j["defaultScene"] = Project::GetDefaultScene();

    std::string filePath = Project::GetDirectory() + "/" + Project::GetName() + ".linkproject";
    std::ofstream file(filePath);
    if (!file.is_open())
        return false;

    file << j.dump(2);
    return true;
}

bool Serializer::LoadProject(const std::string& filePath)
{
    namespace fs = std::filesystem;

    std::ifstream file(filePath);
    if (!file.is_open())
        return false;

    json j = json::parse(file, nullptr, false);
    if (j.is_discarded())
        return false;

    if (!j.contains("name"))
        return false;

    fs::path projectDir = fs::path(filePath).parent_path();
    Project::SetDirectory(projectDir.string());
    Project::SetName(j["name"].get<std::string>());

    if (j.contains("defaultScene"))
        Project::SetDefaultScene(j["defaultScene"].get<std::string>());

    return true;
}
