#pragma once
#include <QVector3D>
#include <QQuaternion>
#include <QSet>
#include <Qt>
class FlightController {
public:
    QVector3D position{0,0,18};
    QVector3D velocity{0,0,0};
    QQuaternion rotation{};
    float throttle=0;
    bool docked=false;
    void reset();
    void update(float dt,const QSet<int>& keys);
    void look(float dx,float dy);
    float speed() const {return velocity.length();}
};
