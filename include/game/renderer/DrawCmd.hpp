#pragma once

#include "game/renderer/Texture.hpp"

struct DrawCmd  {
    Texture*  texture;
    float     x, y, w, h;
    float     rotation;
    float     r, g, b, a;
};