#include "ComponentRegistry.h"
#include "GameObject.h"
#include "components/TransformComponent.h"
#include "components/BoxRendererComponent.h"
#include "components/RigidBodyComponent.h"
#include "components/BoxColliderComponent.h"

std::unordered_map<std::string, ComponentRegistry::FactoryFn> ComponentRegistry::s_NameToFactory;
std::unordered_map<std::type_index, std::string> ComponentRegistry::s_TypeToName;

void ComponentRegistry::Init()
{
    Register<TransformComponent>("TransformComponent");
    Register<BoxRendererComponent>("BoxRendererComponent");
    Register<RigidBodyComponent>("RigidBodyComponent");
    Register<BoxColliderComponent>("BoxColliderComponent");
}
