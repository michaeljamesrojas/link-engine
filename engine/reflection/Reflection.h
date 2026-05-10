#pragma once

#include <functional>
#include <typeindex>
#include <unordered_map>
#include <vector>
#include "../shared/PropertyDescriptor.h"
#include "../ecs/Component.h"

class GameObject;

// Describes how to create a component type and check if it already exists on an object.
// Used by the editor to populate the "Add Component" dropdown without knowing concrete types.
struct ComponentFactory {
    std::string name;
    std::function<void(GameObject*)> create;
    std::function<bool(const GameObject*)> exists;
};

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

    // Register an external display name for a component type.
    // The component itself has no awareness of this name — it's purely external metadata.
    template <typename T>
    static void RegisterName(const std::string& name)
    {
        s_Names[std::type_index(typeid(T))] = name;
    }

    // Get the display name for a component instance. Returns "Unknown" if unregistered.
    static const std::string& GetName(Component* component)
    {
        static const std::string unknown = "Unknown";
        auto it = s_Names.find(std::type_index(typeid(*component)));
        if (it != s_Names.end())
            return it->second;
        return unknown;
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

    // Get all registered component factories (for "Add Component" UI).
    static const std::vector<ComponentFactory>& GetComponentFactories() { return s_ComponentFactories; }

    // Initialize all reflection bindings. Called once at startup.
    static void Init();

private:
    static std::unordered_map<std::type_index, PropertyFactory> s_Factories;
    static std::unordered_map<std::type_index, std::string> s_Names;
    static std::vector<ComponentFactory> s_ComponentFactories;
};
