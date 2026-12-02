#pragma once
#include "../core/SceneNode.h"
#include <memory>
class Spacecraft {
public:
    Spacecraft();
    std::unique_ptr<SceneNode> root;
    SceneNode* exhaust=nullptr;
    void update(float throttle,float time);
};
