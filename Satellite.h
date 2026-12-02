#pragma once
#include "../core/SceneNode.h"
#include <memory>
class Satellite {
public:
    Satellite();
    std::unique_ptr<SceneNode> root;
    SceneNode* antenna=nullptr;
    void update(float time);
};
