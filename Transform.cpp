#include "Transform.h"
QMatrix4x4 Transform::matrix() const {
    QMatrix4x4 m;
    m.translate(position);
    m.rotate(rotation);
    m.scale(scale);
    return m;
}
