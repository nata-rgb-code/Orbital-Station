#pragma once
#include <QMatrix4x4>
#include <QVector3D>
class Camera {
public:
    QVector3D position{0,4,28};
    QVector3D target{0,0,0};
    QMatrix4x4 view() const;
    QMatrix4x4 projection(float aspect) const;
};
