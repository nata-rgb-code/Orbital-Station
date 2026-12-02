#pragma once
#include "../core/SceneNode.h"
#include <memory>
class Earth {
public:
    Earth();
    std::unique_ptr<SceneNode> root;
    SceneNode* planet=nullptr;
    SceneNode* clouds=nullptr;
    void update(float time);
};
