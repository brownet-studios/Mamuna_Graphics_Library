#version 460 core

layout(location = 0) in vec4 aPos;

layout(std430) buffer projPos {
	mat4 proj;
	mat4 view;
};

layout(std430) buffer posCam {
	vec3 pos;
};

void main(){
	gl_Position = proj * view * aPos;

	
	float size = 60.0 - (distance(pos, aPos.xyz) * 0.09);

	gl_PointSize = size;
	
}
