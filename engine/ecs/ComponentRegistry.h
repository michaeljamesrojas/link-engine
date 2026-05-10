#pragma once

#include <functional>
#include <string>
#include <typeindex>
#include <unordered_map>
#include "GameObject.h"

// Maps type name strings to factory functions for serialization/deserialization.
// When loading a scene from JSON, a string like "BoxRendererComponent" is looked up
// here to create the actual component on a GameObject.
class ComponentRegistry {
public:
    using FactoryFn = std::function<Component*(GameObject*)>;

    template <typename T>
    static void Register(const std::string& typeName)
    {
        s_NameToFactory[typeName] = [](GameObject* obj) -> Component* {
            return obj->AddComponent<T>();
        };
        s_TypeToName[std::type_index(typeid(T))] = typeName;
    }

    static Component* Create(const std::string& typeName, GameObject* obj)
    {
        auto it = s_NameToFactory.find(typeName);
        if (it != s_NameToFactory.end())
            return it->second(obj);
        return nullptr;
    }

    static const std::string& GetTypeName(Component* component)
    {
        static const std::string empty;
        auto it = s_TypeToName.find(std::type_index(typeid(*component)));
        if (it != s_TypeToName.end())
            return it->second;
        return empty;
    }

    static bool HasType(const std::string& typeName)
    {
        return s_NameToFactory.find(typeName) != s_NameToFactory.end();
    }

    static void Init();

private:
    static std::unordered_map<std::string, FactoryFn> s_NameToFactory;
    static std::unordered_map<std::type_index, std::string> s_TypeToName;
};
