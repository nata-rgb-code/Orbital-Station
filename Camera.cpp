#include "Camera.h"
QMatrix4x4 Camera::view() const {QMatrix4x4 m;m.lookAt(position,target,{0,1,0});return m;}
QMatrix4x4 Camera::projection(float aspect) const {QMatrix4x4 m;m.perspective(60.f,aspect,0.1f,600.f);return m;}
