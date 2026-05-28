#include "game/scenes/TitleScene.hpp"

#include "game/graphics/FrameMesh.hpp"
#include "game/graphics/Texture.hpp"
#include "game/renderer/Renderer2D.hpp"

#include <memory>

static std::unique_ptr<Texture> trollTexture;

TitleScene::TitleScene() {}
TitleScene::~TitleScene() {}

void TitleScene::create()
{
    trollTexture = std::make_unique<Texture>("troll.png", true);
}

void TitleScene::update(double dt){}

void TitleScene::render()
{
    FrameMesh mesh(
        300.0f,
        200.0f,
        246.0f,
        204.0f,
        0.0f,
        0.0f,
        1.0f,
        1.0f);

    Renderer2D::drawMesh(mesh, trollTexture.get());
}
