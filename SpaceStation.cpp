#include "SpaceStation.h"
#include <QtMath>
#include <cmath>
namespace {
Transform t(QVector3D p,QVector3D s,QQuaternion r={}){Transform out;out.position=p;out.scale=s;out.rotation=r;return out;}
}
SpaceStation::SpaceStation(){
  root=std::make_unique<SceneNode>("Station");
  auto metal=Materials::metal(),hull=Materials::hull(),solar=Materials::solar();
  root->add("CentralCore",MeshKind::Cylinder,t({0,0,0},{2,7,2},QQuaternion::fromAxisAndAngle(1,0,0,90)),hull);
  root->add("CoreHub",MeshKind::Sphere,t({0,0,0},{2.7f,2.7f,2.7f}),metal);
  root->add("LongTruss",MeshKind::Cube,t({0,0,0},{20,.28f,.28f}),metal);
  root->add("ForwardPort",MeshKind::Cylinder,t({0,0,5},{1.6f,.65f,1.6f},QQuaternion::fromAxisAndAngle(1,0,0,90)),Materials::dark());
  root->add("ForwardPortRim",MeshKind::Cylinder,t({0,0,5.35f},{1.9f,.14f,1.9f},QQuaternion::fromAxisAndAngle(1,0,0,90)),metal);
  root->add("RearSection",MeshKind::Cylinder,t({0,0,-5},{1.4f,4.f,1.4f},QQuaternion::fromAxisAndAngle(1,0,0,90)),hull);
  for(int side:{-1,1}){
    float s=float(side);
    root->add("SideHub",MeshKind::Sphere,t({s*4.5f,0,0},{1.7f,1.7f,1.7f}),hull);
    auto& wing=root->add("PanelHinge",MeshKind::None,t({s*10.f,0,0},{1,1,1}),metal);
    if(side<0)leftPanel=&wing;else rightPanel=&wing;
    for(int i=0;i<3;i++){
       wing.add("SolarCell",MeshKind::Cube,t({s*(1.9f+i*3.4f),0,0},{3.05f,.09f,6.2f}),solar);
       wing.add("PanelFrame",MeshKind::Cube,t({s*(1.9f+i*3.4f),0,0},{3.15f,.12f,.15f}),metal);
    }
  }
  auto& dish=root->add("DishPivot",MeshKind::None,t({0,2.0f,-1},{1,1,1}),metal);
  antenna=&dish;
  dish.add("Mast",MeshKind::Cylinder,t({0,.9f,0},{.13f,1.9f,.13f}),metal);
  dish.add("Dish",MeshKind::Sphere,t({0,2.0f,0},{1.9f,.26f,1.9f}),hull);
  root->add("NavLeft",MeshKind::Sphere,t({-9.5f,.3f,0},{.32f,.32f,.32f}),Materials::red());
  root->add("NavRight",MeshKind::Sphere,t({9.5f,.3f,0},{.32f,.32f,.32f}),Materials::green());
}
void SpaceStation::update(float time){
  if(leftPanel)leftPanel->transform.rotation=QQuaternion::fromAxisAndAngle(1,0,0,10.f*std::sin(time*.16f));
  if(rightPanel)rightPanel->transform.rotation=QQuaternion::fromAxisAndAngle(1,0,0,-10.f*std::sin(time*.16f));
  if(antenna)antenna->transform.rotation=QQuaternion::fromAxisAndAngle(0,1,0,time*9.f);
}
