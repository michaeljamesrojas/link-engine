#pragma once

#include <functional>
#include <typeindex>
#include <unordered_map>
#include "PropertyDescriptor.h"
#include "Component.h"

// External reflection system — observes components without them knowing.
// Components are atoms; this is the "universal law" that describes their properties
// to the editor, serialization, or any other external system.
class Reflection {
public:
    using PropertyFactory = std::function<PropertyList(Component*)>;

    // Register a property factory for a component type.
    // The factory receives a typed pointer and returns the list of observable properties.
    template <typename T>
    static void Register(std::function<PropertyList(T*)> factory)
    {
        s_Factories[std::type_index(typeid(T))] = [factory](Component* c) {
            return factory(static_cast<T*>(c));
        };
    }

    // Query the properties of any component — the component doesn't know this is happening.
    static PropertyList GetProperties(Component* component)
    {
        auto it = s_Factories.find(std::type_index(typeid(*component)));
        if (it != s_Factories.end())
            return it->second(component);
        return {};
    }

    // Check if a component type has reflection registered.
    static bool HasReflection(Component* component)
    {
        return s_Factories.find(std::type_index(typeid(*component))) != s_Factories.end();
    }

    // Initialize all reflection bindings. Called once at startup.
    static void Init();

private:
    static std::unordered_map<std::type_index, PropertyFactory> s_Factories;
};
