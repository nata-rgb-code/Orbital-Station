#include "Satellite.h"
#include <cmath>
namespace {Transform t(QVector3D p,QVector3D s,QQuaternion r={}){Transform x;x.position=p;x.scale=s;x.rotation=r;return x;}}
Satellite::Satellite(){
 root=std::make_unique<SceneNode>("Satellite");
 root->add("Bus",MeshKind::Cube,t({0,0,0},{1.3f,1.2f,1.8f}),Materials::metal());
 root->add("Lens",MeshKind::Cylinder,t({0,0,-1.1f},{.7f,.7f,1.0f},QQuaternion::fromAxisAndAngle(1,0,0,90)),Materials::dark());
 for(int s:{-1,1}){
   root->add("Boom",MeshKind::Cube,t({float(s)*1.6f,0,0},{2.0f,.09f,.09f}),Materials::metal());
   root->add("Panel",MeshKind::Cube,t({float(s)*3.15f,0,0},{2.9f,.06f,1.7f}),Materials::solar());
 }
 auto& pivot=root->add("AntennaPivot",MeshKind::None,t({0,.75f,.1f},{1,1,1}),Materials::metal());antenna=&pivot;
 pivot.add("Dish",MeshKind::Sphere,t({0,.5f,0},{1.1f,.18f,1.1f}),Materials::hull());
}
void Satellite::update(float time){if(antenna)antenna->transform.rotation=QQuaternion::fromAxisAndAngle(0,1,0,time*15.f);}
