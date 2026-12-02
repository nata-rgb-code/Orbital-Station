#pragma once
#include <QVector3D>
class OrbitAnimator {
public:
    static QVector3D circular(float time,float radius,float speed,float height=0,float phase=0);
};
