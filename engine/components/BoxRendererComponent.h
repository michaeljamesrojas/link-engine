#pragma once

#include "../Component.h"
#include "../Math.h"

class BoxRendererComponent : public Component {
public:
    int width;
    int height;
    Color color;

    BoxRendererComponent(int w, int h, Color col)
        : width(w)
        , height(h)
        , color(col)
    {}
};
