#pragma once
#include <QVector3D>
#include <QQuaternion>
#include <QMatrix4x4>
struct Transform {
    QVector3D position{0,0,0};
    QQuaternion rotation{};
    QVector3D scale{1,1,1};
    QMatrix4x4 matrix() const;
};
