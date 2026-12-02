#version 330 core
in vec2 texCoord;
out vec4 FragColor;
uniform sampler2D sourceTexture;
void main(){vec3 x=texture(sourceTexture,texCoord).rgb;FragColor=vec4(x/(x+vec3(1)),1);}
