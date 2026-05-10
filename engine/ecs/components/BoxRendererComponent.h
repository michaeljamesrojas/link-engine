#pragma once

#include "../Component.h"
#include "../../shared/Math.h"

class BoxRendererComponent : public Component {
public:
    int width;
    int height;
    Color color;

    BoxRendererComponent()
        : width(0)
        , height(0)
        , color{255, 255, 255, 255}
    {}

    BoxRendererComponent(int w, int h, Color col)
        : width(w)
        , height(h)
        , color(col)
    {}
};
