#include "OrbitAnimator.h"
#include <cmath>
QVector3D OrbitAnimator::circular(float time,float radius,float speed,float height,float phase){
    float a=time*speed+phase;
    return {radius*std::cos(a),height+2.f*std::sin(a*.72f),radius*std::sin(a)};
}
