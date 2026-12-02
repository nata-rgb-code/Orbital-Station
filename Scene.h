#pragma once
#include "../objects/SpaceStation.h"
#include "../objects/Spacecraft.h"
#include "../objects/Satellite.h"
#include "../objects/Earth.h"
#include "../simulation/FlightController.h"
#include "../simulation/DockingSystem.h"
#include "../graphics/Camera.h"
#include <QSet>
class Scene {
public:
    SpaceStation station;
    Spacecraft spacecraft;
    Satellite satellite;
    Earth earth;
    FlightController flight;
    DockingSystem docking;
    Camera camera;
    float time=0;
    int cameraMode=0;
    bool paused=false;
    QString message;
    float messageTime=0;
    void update(float dt,const QSet<int>& keys);
    bool dock();
    void reset();
};
