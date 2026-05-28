#include "game/scenes/TitleScene.hpp"
#include "game/graphics/RectangleMesh.hpp"
#include "game/graphics/Texture.hpp"

TitleScene::TitleScene() {}

TitleScene::~TitleScene() {}

void TitleScene::create()
{
    LOG("No se w");

    std::unique_ptr<RectangleMesh> rec = std::make_unique<RectangleMesh>(0, 0, 0, 50, 50, glm::vec4(1, 1, 1, 0), 0);
    for (auto &&i : rec->getVertices())
    {
        LOG("[TitleScene] Vertex position x:%f, y:%f, z:%f", i->position.x, i->position.y, i->position.z);
    }

    std::unique_ptr<Texture> tex = std::make_unique<Texture>("troll.png", true);
    LOG("[TitleScene] loaded troll image width:%i, height:%i", tex->width, tex->height);
}

void TitleScene::update(double dt) {};
void TitleScene::render() {};