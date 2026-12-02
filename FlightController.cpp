#include "FlightController.h"
#include <QtMath>
#include <algorithm>
void FlightController::reset(){position={0,0,18};velocity={0,0,0};rotation={};throttle=0;docked=false;}
void FlightController::update(float dt,const QSet<int>& k){
 if(docked){throttle=0;return;}
 float thrust=k.contains(Qt::Key_Shift)?13.f:5.f;
 QVector3D local;
 if(k.contains(Qt::Key_W))local+=QVector3D(0,0,-1);
 if(k.contains(Qt::Key_S))local+=QVector3D(0,0,1);
 if(k.contains(Qt::Key_A))local+=QVector3D(-1,0,0);
 if(k.contains(Qt::Key_D))local+=QVector3D(1,0,0);
 if(k.contains(Qt::Key_Space))local+=QVector3D(0,1,0);
 if(k.contains(Qt::Key_Control))local+=QVector3D(0,-1,0);
 throttle=local.length()>0.001f?1.f:0.f;
 if(throttle>0)velocity+=rotation.rotatedVector(local.normalized())*thrust*dt;
 if(k.contains(Qt::Key_X))velocity*=std::max(0.f,1.f-4.f*dt);
 if(k.contains(Qt::Key_Q))rotation=rotation*QQuaternion::fromAxisAndAngle(0,0,1,80.f*dt);
 if(k.contains(Qt::Key_E))rotation=rotation*QQuaternion::fromAxisAndAngle(0,0,1,-80.f*dt);
 float maximum=k.contains(Qt::Key_Shift)?35.f:18.f;
 if(velocity.length()>maximum)velocity=velocity.normalized()*maximum;
 position+=velocity*dt;
}
void FlightController::look(float dx,float dy){
 if(docked)return;
 rotation=(rotation*QQuaternion::fromAxisAndAngle(0,1,0,-dx*.17f)
                   *QQuaternion::fromAxisAndAngle(1,0,0,-dy*.17f)).normalized();
}
