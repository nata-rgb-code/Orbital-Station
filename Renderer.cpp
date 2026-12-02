#include "Renderer.h"
#include "../core/Scene.h"
#include <QDebug>
#include <QMatrix3x3>
#include <cmath>
#include <algorithm>
bool Renderer::initialize(){
 initializeOpenGLFunctions();
 glEnable(GL_DEPTH_TEST);glEnable(GL_CULL_FACE);glCullFace(GL_BACK);
 glEnable(GL_MULTISAMPLE);
 if(!program.addShaderFromSourceFile(QOpenGLShader::Vertex,":/shaders/object.vert") ||
    !program.addShaderFromSourceFile(QOpenGLShader::Fragment,":/shaders/object.frag") ||
    !program.link()){
   qWarning()<<"Shader error:"<<program.log();return false;
 }
 cube=std::make_unique<Mesh>();sphere=std::make_unique<Mesh>();cylinder=std::make_unique<Mesh>();
 cube->upload(this,Mesh::cube());sphere->upload(this,Mesh::sphere());cylinder->upload(this,Mesh::cylinder());
 textures.initialize();return true;
}
void Renderer::resize(int w,int h){width=w;height=h;glViewport(0,0,w,h);}
void Renderer::drawNode(const SceneNode& node,const QMatrix4x4& parent){
 QMatrix4x4 model=parent*node.transform.matrix();
 Mesh* mesh=nullptr;
 if(node.mesh==MeshKind::Cube)mesh=cube.get();
 if(node.mesh==MeshKind::Sphere)mesh=sphere.get();
 if(node.mesh==MeshKind::Cylinder)mesh=cylinder.get();
 if(mesh){
   program.setUniformValue("uModel",model);
   program.setUniformValue("uMVP",vp*model);
   program.setUniformValue("uNormal",model.normalMatrix());
   program.setUniformValue("uColor",node.material.color);
   program.setUniformValue("uEmission",node.material.emission);
   program.setUniformValue("uShininess",node.material.shininess);
   program.setUniformValue("uAmbient",node.material.ambient);
   program.setUniformValue("uHasTex",node.material.texture>0);
   if(node.material.texture>0)textures.bind(node.material.texture);
   mesh->render(this);
 }
 for(const auto& child:node.children)drawNode(*child,model);
}
void Renderer::render(const Scene& scene){
 glViewport(0,0,width,height);
 glClearColor(.009f,.014f,.040f,1.f);
 glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 currentCamera=scene.camera;
 vp=currentCamera.projection(float(width)/float(height>0?height:1))*currentCamera.view();
 program.bind();
 program.setUniformValue("uEye",currentCamera.position);
 program.setUniformValue("uLightDir",QVector3D(-.5f,.75f,.4f).normalized());
 program.setUniformValue("uSampler",0);
 QMatrix4x4 identity;
 drawNode(*scene.earth.root,identity);
 drawNode(*scene.station.root,identity);
 drawNode(*scene.satellite.root,identity);
 if(scene.cameraMode!=1)drawNode(*scene.spacecraft.root,identity);
 // Background star particles as tiny emissive spheres; depth-tested in world space.
 Material star;star.color={.85f,.90f,1.f};star.emission={.75f,.82f,1.f};star.ambient=1;
 for(int i=0;i<140;i++){
    float a=2.3999632f*i;
    float y=1.f-2.f*(i+.5f)/140.f;
    float r=std::sqrt(std::max(0.f,1.f-y*y));
    Transform t;t.position={r*std::cos(a)*230.f,y*230.f,r*std::sin(a)*230.f};
    t.scale={.34f,.34f,.34f};
    SceneNode n("star");n.mesh=MeshKind::Sphere;n.transform=t;n.material=star;
    drawNode(n,identity);
 }
 program.release();
}
