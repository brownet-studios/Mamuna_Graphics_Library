#version 460 core

layout(local_size_x = 16, local_size_y = 32, local_size_z = 1) in;

layout(std430)buffer targets{
	vec4 tPos[];
};

layout(std430, binding = 0) buffer vertexes {
	vec4 pos[];
};

void main(){
	uint index = gl_GlobalInvocationID.z * gl_WorkGroupSize.x * gl_WorkGroupSize.y + 
		gl_GlobalInvocationID.y * gl_WorkGroupSize.x + gl_GlobalInvocationID.x;
	float x = gl_LocalInvocationID.x * 8;
	float y = gl_LocalInvocationID.y * 8;
	float z = gl_GlobalInvocationID.z * 8;
	pos[index] = vec4(x - (8 * 8), y - (8 * 16), z - (8 * 2), 1.0);
	tPos[index] = vec4(x - (8 * 8), y - (8 * 16), z - (8 * 2), 1.0);
}
