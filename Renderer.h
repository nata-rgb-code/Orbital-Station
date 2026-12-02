#pragma once
#include "Mesh.h"
#include "TextureManager.h"
#include "../core/SceneNode.h"
#include "Camera.h"
#include <QOpenGLShaderProgram>
#include <memory>
class Scene;
class Renderer : protected QOpenGLFunctions_3_3_Core {
public:
    bool initialize();
    void resize(int w,int h);
    void render(const Scene& scene);
private:
    void drawNode(const SceneNode& node,const QMatrix4x4& parent);
    std::unique_ptr<Mesh> cube,sphere,cylinder;
    QOpenGLShaderProgram program;
    TextureManager textures;
    Camera currentCamera;
    QMatrix4x4 vp;
    int width=1,height=1;
};
