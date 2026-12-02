#include "DockingSystem.h"
#include <QVector3D>
#include <cmath>
float DockingSystem::distance(const FlightController& ship) const {return (ship.position-QVector3D(0,0,targetZ)).length();}
bool DockingSystem::attempt(FlightController& ship){
  // Ship nose points toward -Z. Docking is accepted only at close range and low speed.
  const QVector3D forward=ship.rotation.rotatedVector({0,0,-1});
  if(distance(ship)<2.0f && ship.speed()<1.6f && QVector3D::dotProduct(forward,{0,0,-1})>.96f){
    ship.position={0,0,targetZ};ship.velocity={0,0,0};ship.rotation={};ship.docked=true;return true;
  }
  return false;
}
QString DockingSystem::status(const FlightController& ship) const {
 if(ship.docked)return "СТЫКОВКА ВЫПОЛНЕНА  ·  R для нового вылета";
 return distance(ship)<2.0f?"ЗОНА СТЫКОВКИ: снизьте скорость и выровняйте корабль · F":"СБЛИЖЕНИЕ: W вперёд, X тормоз, F стыковка";
}
