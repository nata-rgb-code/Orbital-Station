#include "Material.h"
namespace Materials {
Material hull(){return {{0.83f,0.87f,0.91f},{0,0,0},50,0.16f,3};}
Material dark(){return {{0.13f,0.21f,0.30f},{0,0,0},80,0.10f,0};}
Material solar(){return {{0.21f,0.35f,0.66f},{0,0,0},72,0.12f,2};}
Material metal(){return {{0.57f,0.65f,0.76f},{0,0,0},90,0.14f,0};}
Material engine(){return {{0.19f,0.53f,0.94f},{0.35f,1.1f,2.2f},20,0.25f,0};}
Material green(){return {{0.06f,0.65f,0.33f},{0.05f,0.62f,0.21f},20,0.3f,0};}
Material red(){return {{0.86f,0.12f,0.14f},{0.8f,0.08f,0.09f},20,0.3f,0};}
Material earth(){return {{0.96f,0.99f,1.0f},{0,0,0},14,0.10f,1};}
Material cloud(){return {{0.68f,0.78f,0.94f},{0,0,0},10,0.1f,4};}
}
