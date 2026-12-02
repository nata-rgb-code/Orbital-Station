#include "Spacecraft.h"
#include <cmath>
namespace {Transform t(QVector3D p,QVector3D s,QQuaternion r={}){Transform x;x.position=p;x.scale=s;x.rotation=r;return x;}}
Spacecraft::Spacecraft(){
  root=std::make_unique<SceneNode>("Ship");
  auto hull=Materials::hull(),metal=Materials::metal();
  root->add("Fuselage",MeshKind::Sphere,t({0,0,0},{1.6f,1.5f,5.f}),hull);
  root->add("Cockpit",MeshKind::Sphere,t({0,.48f,-1.12f},{1.0f,.6f,1.7f}),Materials::dark());
  root->add("LeftWing",MeshKind::Cube,t({-2.0f,-.24f,.45f},{3.1f,.17f,2.3f},QQuaternion::fromAxisAndAngle(0,0,1,-9)),metal);
  root->add("RightWing",MeshKind::Cube,t({2.0f,-.24f,.45f},{3.1f,.17f,2.3f},QQuaternion::fromAxisAndAngle(0,0,1,9)),metal);
  for(int side:{-1,1}){
    float x=float(side)*.72f;
    root->add("Engine",MeshKind::Cylinder,t({x,-.3f,1.9f},{.75f,1.4f,.75f},QQuaternion::fromAxisAndAngle(1,0,0,90)),Materials::dark());
    auto& e=root->add("Flame",MeshKind::Sphere,t({x,-.3f,2.65f},{.55f,.55f,.85f}),Materials::engine());
    if(side==1)exhaust=&e;
    root->add("TailFin",MeshKind::Cube,t({float(side)*1.6f,.40f,1.2f},{.14f,.9f,1.5f}),metal);
  }
  root->add("NoseDockConnector",MeshKind::Cylinder,t({0,0,-2.45f},{.53f,.24f,.53f},QQuaternion::fromAxisAndAngle(1,0,0,90)),metal);
  root->add("LeftNav",MeshKind::Sphere,t({-3.35f,0,.45f},{.2f,.2f,.2f}),Materials::red());
  root->add("RightNav",MeshKind::Sphere,t({3.35f,0,.45f},{.2f,.2f,.2f}),Materials::green());
}
void Spacecraft::update(float throttle,float time){
  if(exhaust){float f=.6f+std::max(0.f,throttle)*.9f+.07f*std::sin(time*21.f);exhaust->transform.scale={.55f,.55f,f};}
}
