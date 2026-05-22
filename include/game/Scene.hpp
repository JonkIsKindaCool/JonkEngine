#pragma once

#include "game/utils/Logger.hpp"

class Scene
{
private:
public:
    Scene();
    virtual ~Scene();

    virtual void create();
    virtual void update(double dt);
    virtual void render();
};