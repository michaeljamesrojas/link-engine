#pragma once

#include "../Component.h"
#include "../Math.h"

class BoxColliderComponent : public Component {
public:
    int width;
    int height;

    BoxColliderComponent(int w, int h)
        : width(w)
        , height(h)
    {}
};
