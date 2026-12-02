#include "Scene.h"
#include "../simulation/OrbitAnimator.h"
void Scene::reset(){flight.reset();message="НОВЫЙ ПОЛЁТ";messageTime=2.f;}
bool Scene::dock(){bool ok=docking.attempt(flight);message=ok?"УСПЕШНАЯ СТЫКОВКА":"СТЫКОВКА НЕВОЗМОЖНА: дистанция, скорость или ориентация";messageTime=3.5f;return ok;}
void Scene::update(float dt,const QSet<int>& keys){
 if(!paused){
   time+=dt;flight.update(dt,keys);
   station.update(time);satellite.update(time);earth.update(time);
   satellite.root->transform.position=OrbitAnimator::circular(time,24.f,.12f,7.f,.8f);
   satellite.root->transform.rotation=QQuaternion::fromAxisAndAngle(0,1,0,time*19.f);
   spacecraft.root->transform.position=flight.position;
   spacecraft.root->transform.rotation=flight.rotation;
   spacecraft.update(flight.throttle,time);
 }
 if(messageTime>0)messageTime-=dt;
 const auto p=flight.position;
 if(cameraMode==0){
    camera.position=p+flight.rotation.rotatedVector({0,3.4f,11.5f});
    camera.target=p+flight.rotation.rotatedVector({0,0,-9});
 } else if(cameraMode==1){
    camera.position=p+flight.rotation.rotatedVector({0,.7f,-1.45f});
    camera.target=camera.position+flight.rotation.rotatedVector({0,0,-20});
 } else {
    camera.position={27,19,38};camera.target={0,0,0};
 }
}
