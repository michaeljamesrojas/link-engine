#include "Reflection.h"
#include "components/TransformComponent.h"
#include "components/BoxRendererComponent.h"
#include "components/RigidBodyComponent.h"
#include "components/BoxColliderComponent.h"

// Static storage
std::unordered_map<std::type_index, Reflection::PropertyFactory> Reflection::s_Factories;
std::unordered_map<std::type_index, std::string> Reflection::s_Names;

// All reflection bindings live here — external to the components.
// Components are atoms; they don't know this file exists.
void Reflection::Init()
{
    // External display names — components have no awareness of these
    RegisterName<TransformComponent>("Transform");
    RegisterName<BoxRendererComponent>("Box Renderer");
    RegisterName<RigidBodyComponent>("Rigid Body");
    RegisterName<BoxColliderComponent>("Box Collider");

    Register<TransformComponent>([](TransformComponent* t) {
        PropertyList props;
        PROPERTY(props, Vector2, t->position);
        PROPERTY(props, Vector2, t->scale);
        PROPERTY(props, Float, t->rotation);
        return props;
    });

    Register<BoxRendererComponent>([](BoxRendererComponent* r) {
        PropertyList props;
        PROPERTY(props, Int, r->width);
        PROPERTY(props, Int, r->height);
        PROPERTY(props, Color, r->color);
        return props;
    });

    Register<RigidBodyComponent>([](RigidBodyComponent* rb) {
        PropertyList props;
        PROPERTY(props, Vector2, rb->velocity);
        return props;
    });

    Register<BoxColliderComponent>([](BoxColliderComponent* bc) {
        PropertyList props;
        PROPERTY(props, Int, bc->width);
        PROPERTY(props, Int, bc->height);
        return props;
    });
}
