#include "SceneNode.h"
#include <utility>
SceneNode::SceneNode(QString label):name(std::move(label)){}
SceneNode& SceneNode::add(QString label,MeshKind kind,const Transform& tr,const Material& mat){
    auto node=std::make_unique<SceneNode>(std::move(label));
    node->mesh=kind;node->transform=tr;node->material=mat;
    children.emplace_back(std::move(node));
    return *children.back();
}
