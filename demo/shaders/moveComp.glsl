#version 460 core

layout(local_size_x = 16, local_size_y = 32, local_size_z = 1)in;

layout(std430) readonly buffer targets{
	vec4 tPos[];
};

layout(std430)buffer vertexes{
	vec4 pos[];
};

layout(std430) readonly buffer deltas{
	float delta;
};

void main(){
	float speed = 25.0;
	uint index = gl_GlobalInvocationID.z * gl_WorkGroupSize.y * gl_WorkGroupSize.x +
		gl_GlobalInvocationID.y * gl_WorkGroupSize.x + gl_GlobalInvocationID.x;
	
	vec3 dir = vec3(0.0);
	float len = length(tPos[index].xyz - pos[index].xyz);
	if(len != 0.0){
		dir = (tPos[index].xyz - pos[index].xyz) / len;
	
		float stepSize = speed * max(delta, 0.0);
		dir *= stepSize;

		if(len <= stepSize){
			pos[index] = tPos[index];	
		}
		else {
			pos[index] += vec4(dir, 0.0);
		}
	}

	barrier();
}
