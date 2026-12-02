#pragma once
#include <QVector3D>
struct Material {
    QVector3D color{0.75f,0.8f,0.88f};
    QVector3D emission{0,0,0};
    float shininess=32.0f;
    float ambient=0.14f;
    int texture=0; // 0 none, 1 Earth, 2 solar, 3 hull, 4 cloud
};
namespace Materials {
    Material hull(); Material dark(); Material solar(); Material metal();
    Material engine(); Material green(); Material red(); Material earth(); Material cloud();
}
