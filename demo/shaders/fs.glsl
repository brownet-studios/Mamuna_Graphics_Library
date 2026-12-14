#version 460 core

uniform sampler2D sphere;

out vec4 color;

void main(){
	color = texture(sphere, gl_PointCoord) * vec4(0.8, 0.1, 0.1, 0.5);
}
