#pragma once
#include "../core/SceneNode.h"
#include <memory>
class SpaceStation {
public:
    SpaceStation();
    std::unique_ptr<SceneNode> root;
    SceneNode* leftPanel=nullptr;
    SceneNode* rightPanel=nullptr;
    SceneNode* antenna=nullptr;
    void update(float time);
};
