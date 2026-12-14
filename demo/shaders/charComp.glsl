#version 460 core

layout(local_size_x = 16, local_size_y = 32, local_size_z = 1) in;

layout(std430) buffer targets {
	vec4 tPos[];
};

layout(std430) buffer charInfo {
	uint index;
	uint width;
	uint height;
};

layout(binding = 0) uniform sampler2D font;

void main(){
	ivec2 size = textureSize(font, 0);
	uint gIndex = gl_GlobalInvocationID.z * gl_WorkGroupSize.x * gl_WorkGroupSize.y + 
		gl_GlobalInvocationID.y * gl_WorkGroupSize.x + gl_GlobalInvocationID.x;

	uint columns = width / 16;
	uint x = ((index % columns) * 16) + gl_LocalInvocationID.x;
	uint y = ((index / columns) * 32) + (31 - gl_LocalInvocationID.y);

	float color = texelFetch(font, ivec2(x, y), 0).g;	

	if(color >= 0.1){
		float tX = gl_LocalInvocationID.x * 8;
		float tY = gl_LocalInvocationID.y * 8;
		float tZ = gl_GlobalInvocationID.z * 8;

		tPos[gIndex] = vec4(tX - (8 * 8),-tY + (8 * 16),tZ - (8 * 2), 1.0);
	}
}
