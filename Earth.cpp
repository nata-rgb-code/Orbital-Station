#include "Earth.h"
Earth::Earth(){
 root=std::make_unique<SceneNode>("EarthRoot");
 root->transform.position={0,-23,-75};
 Transform globe;globe.scale={52,52,52};
 planet=&root->add("Planet",MeshKind::Sphere,globe,Materials::earth());
 Transform layer;layer.scale={52.65f,52.65f,52.65f};
 clouds=&root->add("CloudLayer",MeshKind::Sphere,layer,Materials::cloud());
}
void Earth::update(float time){
 if(planet)planet->transform.rotation=QQuaternion::fromAxisAndAngle(0,1,0,time*.8f);
 if(clouds)clouds->transform.rotation=QQuaternion::fromAxisAndAngle(0,1,0,time*1.05f);
}
