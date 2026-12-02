#pragma once
#include "Transform.h"
#include "../graphics/Material.h"
#include <vector>
#include <memory>
#include <QString>
enum class MeshKind { None, Cube, Sphere, Cylinder };
class SceneNode {
public:
    explicit SceneNode(QString name="node");
    SceneNode& add(QString name, MeshKind kind, const Transform& transform, const Material& material);
    QString name;
    Transform transform;
    Material material;
    MeshKind mesh=MeshKind::None;
    std::vector<std::unique_ptr<SceneNode>> children;
};
