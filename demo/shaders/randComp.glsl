#version 460 core

layout(local_size_x = 16, local_size_y = 32, local_size_z = 1)in;


layout(std430)buffer targets{
	vec4 tPos[];
};

layout(std430)buffer timeBuff{
	float time;
};

float rand(float seed){
	return sin(seed) * 3412.12414;
	
}

float myMod(float x, float y){
	return x - y * floor(x / y);
}

void main(){
	uint index = gl_GlobalInvocationID.z * gl_WorkGroupSize.y * gl_WorkGroupSize.x +
		gl_GlobalInvocationID.y * gl_WorkGroupSize.x + gl_GlobalInvocationID.x;
	float nX = myMod(rand(time + (10 + index)) + 100 , 260) + 20;
	float nY = myMod(rand(time + (10 + index) * 2) + 100, 250);
	float nZ = myMod(rand(time + (10 + index) * 3) + 100, 260) + 20;

	float sX = cos(time + (10 + index) * 4);
	float sY = sin(time + (10 + index) * 5);
	float sZ = cos(time + (10 + index) * 6);

	if(sX < 0) nX = -nX;
	if(sY < 0) nY = -nY;
	if(sZ < 0) nZ = -nZ;

	tPos[index] = vec4(nX, nY, nZ, 1.0);
}
