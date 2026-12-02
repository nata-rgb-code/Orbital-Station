#version 330 core
in vec3 vNormal;
in vec3 vWorld;
in vec2 vUV;
out vec4 FragColor;
uniform vec3 uColor,uEmission,uEye,uLightDir;
uniform float uShininess,uAmbient;
uniform bool uHasTex;
uniform sampler2D uSampler;
void main(){
 vec4 tex=uHasTex?texture(uSampler,vUV):vec4(1.0);
 if(tex.a<0.15)discard;
 vec3 N=normalize(vNormal),L=normalize(uLightDir),V=normalize(uEye-vWorld),H=normalize(L+V);
 float diffuse=max(dot(N,L),0.0);
 float spec=pow(max(dot(N,H),0.0),uShininess)*0.42;
 vec3 color=(uColor*tex.rgb)*(uAmbient+diffuse*0.94)+vec3(spec)+uEmission;
 FragColor=vec4(color,tex.a);
}
