#version 330 core
layout(location=0) in vec3 aPos;
layout(location=1) in vec3 aNormal;
layout(location=2) in vec2 aUV;
uniform mat4 uModel;
uniform mat4 uMVP;
uniform mat3 uNormal;
out vec3 vNormal;
out vec3 vWorld;
out vec2 vUV;
void main(){vNormal=normalize(uNormal*aNormal);vWorld=vec3(uModel*vec4(aPos,1.0));vUV=aUV;gl_Position=uMVP*vec4(aPos,1.0);}
