#pragma once
#include "game/Scene.hpp"

class TitleScene : public Scene
{
private:
public:
    TitleScene();
    ~TitleScene();

    virtual void create() override;
    virtual void update(double dt) override;
    virtual void render() override;
};