#pragma once

#include <SDL.h>
#include "../Component.h"

class BoxRendererComponent : public Component {
public:
    int width;
    int height;
    SDL_Color color;

    BoxRendererComponent(int w, int h, SDL_Color col)
        : width(w)
        , height(h)
        , color(col)
    {}
};
