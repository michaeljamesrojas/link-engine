#pragma once

#include "../Component.h"
#include "../../shared/Math.h"

class BoxColliderComponent : public Component {
public:
    int width;
    int height;

    BoxColliderComponent()
        : width(0)
        , height(0)
    {}

    BoxColliderComponent(int w, int h)
        : width(w)
        , height(h)
    {}
};
