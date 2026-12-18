#include <Mamuna.h>
#include <Mamuna_Math.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define WIDTH 1024
#define HEIGHT 768
#define RADIUS 200

typedef struct VERTEX {
	vec4 pos;
} VERTEX;

int main(){
	Mamuna_Init();
	Mamuna_SetCreationHint(MAMUNA_WIN_WIDTH_SIZE_HINT, WIDTH);
	Mamuna_SetCreationHint(MAMUNA_WIN_HEIGHT_SIZE_HINT, HEIGHT);
	Mamuna_Window* window = Mamuna_CreateWindow("demo");
	Mamuna_Renderer* renderer = Mamuna_CreateRenderer(window);
	Mamuna_SetSwapInterval(window, 0);

	//Mamuna_EnableDebugOutput(renderer);
	Mamuna_Enable(renderer, MAMUNA_BLEND);
	//Mamuna_Enable(renderer, MAMUNA_DEPTH_TEST);
	Mamuna_Enable(renderer, MAMUNA_PROGRAM_POINT_SIZE);
	Mamuna_Disable(renderer, MAMUNA_CULL_FACE);
	//Mamuna_DepthFunc(renderer, MAMUNA_LESS);
	Mamuna_BlendFunc(renderer, MAMUNA_SRC_ALPHA, MAMUNA_ONE_MINUS_SRC_ALPHA);



	Mamuna_Texture* fontBitmap = NULL;
	{
		Mamuna_Image* image = Mamuna_LoadImage("textures/font.png"); 
		int w, h;
		Mamuna_GetImageSize(image, &w, &h);
		fontBitmap = Mamuna_CreateTexture(renderer, MAMUNA_TEXTURE_2D, MAMUNA_FORMAT_TEXTURE_RG8, w, h, 1, 1);
		Mamuna_TextureLoadImage(fontBitmap, image, 0, 0, 0, w, h, 1, 0, MAMUNA_UNSIGNED_BYTE); 
		Mamuna_UnloadImage(image);

		Mamuna_TextureSetParameteri(fontBitmap, MAMUNA_PARAM_TEXTURE_MIN_FILTER, MAMUNA_FILTER_TEXTURE_NEAREST);
		Mamuna_TextureSetParameteri(fontBitmap, MAMUNA_PARAM_TEXTURE_MAG_FILTER, MAMUNA_FILTER_TEXTURE_NEAREST);
		Mamuna_TextureSetParameteri(fontBitmap, MAMUNA_PARAM_TEXTURE_WRAP_S, MAMUNA_WRAP_TEXTURE_CLAMP_TO_EDGE);
		Mamuna_TextureSetParameteri(fontBitmap, MAMUNA_PARAM_TEXTURE_WRAP_T, MAMUNA_WRAP_TEXTURE_CLAMP_TO_EDGE);
	}

	unsigned char* vs = Mamuna_LoadFile("shaders/vs.glsl", NULL);
	unsigned char* fs = Mamuna_LoadFile("shaders/fs.glsl", NULL);
	unsigned char* csR = Mamuna_LoadFile("shaders/randComp.glsl", NULL);
	unsigned char* csC = Mamuna_LoadFile("shaders/cubeComp.glsl", NULL);
	unsigned char* csReset = Mamuna_LoadFile("shaders/resetComp.glsl", NULL);
	unsigned char* csM = Mamuna_LoadFile("shaders/moveComp.glsl", NULL);
	unsigned char* csChar = Mamuna_LoadFile("shaders/charComp.glsl", NULL);


	Mamuna_Shader* shader = Mamuna_CreateShader(renderer, "%v %f", vs, fs);
	Mamuna_Shader* compShaderR = Mamuna_CreateShader(renderer, "%c", csR);
	Mamuna_Shader* compShaderC = Mamuna_CreateShader(renderer, "%c", csC);
	Mamuna_Shader* compShaderReset = Mamuna_CreateShader(renderer, "%c", csReset);
	Mamuna_Shader* compShaderM = Mamuna_CreateShader(renderer, "%c", csM);
	Mamuna_Shader* compShaderChar = Mamuna_CreateShader(renderer, "%c", csChar);

	Mamuna_Texture* sphere = NULL;
	{
		Mamuna_Image* image = Mamuna_LoadImage("textures/kula.png");
		int w, h;
		Mamuna_GetImageSize(image, &w, &h);
		sphere = Mamuna_CreateTexture(renderer, MAMUNA_TEXTURE_2D, MAMUNA_FORMAT_TEXTURE_RGBA8, w, h, 0, 1);
		Mamuna_TextureLoadImage(sphere, image, 0, 0, 0, w, h, 0, 0, MAMUNA_UNSIGNED_BYTE);

		Mamuna_UnloadImage(image);

		Mamuna_TextureSetParameteri(sphere, MAMUNA_PARAM_TEXTURE_MIN_FILTER, MAMUNA_FILTER_TEXTURE_LINEAR);
		Mamuna_TextureSetParameteri(sphere, MAMUNA_PARAM_TEXTURE_MAG_FILTER, MAMUNA_FILTER_TEXTURE_LINEAR);
		Mamuna_TextureSetParameteri(sphere, MAMUNA_PARAM_TEXTURE_WRAP_S, MAMUNA_WRAP_TEXTURE_CLAMP_TO_EDGE);
		Mamuna_TextureSetParameteri(sphere, MAMUNA_PARAM_TEXTURE_WRAP_T, MAMUNA_WRAP_TEXTURE_CLAMP_TO_EDGE);
	}
	
	free(vs);
	free(fs);
	free(csR);
	free(csC);
	free(csReset);
	free(csM);
	free(csChar);

	Mamuna_VAO* vao = Mamuna_CreateVAO(renderer);
	Mamuna_Buffer* vbo = Mamuna_CreateBuffer(renderer, sizeof(VERTEX), 2560);
	Mamuna_Buffer* ebo = Mamuna_CreateBuffer(renderer, sizeof(uint32_t), 1);
	Mamuna_Buffer* timeBuff = Mamuna_CreateBuffer(renderer, sizeof(uint32_t), 1);
	Mamuna_Buffer* targets = Mamuna_CreateBuffer(renderer, sizeof(vec4), 2560);
	Mamuna_Buffer* buffDeltas = Mamuna_CreateBuffer(renderer, sizeof(float), 1);
	Mamuna_Buffer* charInfo = Mamuna_CreateBuffer(renderer, sizeof(uint32_t), 3);


	Mamuna_Buffer* projPos = Mamuna_CreateBuffer(renderer, sizeof(mat4), 3);
	Mamuna_Buffer* posCam = Mamuna_CreateBuffer(renderer, sizeof(vec3), 1);


	{
		VERTEX vertexes = {{ 0.f,  0.f, 0.f, 1.f}};
		uint32_t indices = 0;

		Mamuna_BufferSetElement(renderer, vbo, 0, 1, &vertexes);
		Mamuna_BufferSetElement(renderer, ebo, 0, 1, &indices);
	}

	Mamuna_VAOBindVertexBuffer(vao, vbo, 0, 0, sizeof(VERTEX), 1);
	Mamuna_VAOBindElementBuffer(vao, ebo, MAMUNA_UNSIGNED_INT);
	Mamuna_VAOVertexAttrib(vao, 0, 4, MAMUNA_FLOAT, true, 0, 0);

	
	mat4 proj;
	glm_perspective(glm_rad(90.f), (float)WIDTH / (float)HEIGHT, 0.1f, 3000.f, proj);

	mat4 view;
	vec3 pos = {0.f, 0.f, -150.f};
	glm_lookat(pos, (vec3){0.f, 0.f, 0.f}, (vec3){0.f, 1.f, 0.f}, view);
	
	Mamuna_BufferSetElement(renderer, projPos, 0, 1, proj);
	Mamuna_BufferSetElement(renderer, projPos, 1, 1, view);

	{
		uint32_t w, h;
		Mamuna_GetTextureSize(fontBitmap, &w, &h, NULL, NULL);

		Mamuna_BufferSetElement(renderer, charInfo, 1, 1, &w);
		Mamuna_BufferSetElement(renderer, charInfo, 2, 1, &h);
	}
	
	Mamuna_BufferSetElement(renderer, posCam, 0, 1, pos);

	Mamuna_ShaderAttachBuffer(shader, &projPos, "projPos", MAMUNA_BUFFER_SSBO);
	Mamuna_ShaderAttachBuffer(shader, &posCam, "posCam", MAMUNA_BUFFER_SSBO);
	
	Mamuna_ShaderAttachBuffer(compShaderReset, &vbo, "vertexes", MAMUNA_BUFFER_SSBO);
	Mamuna_ShaderAttachBuffer(compShaderM, &vbo, "vertexes", MAMUNA_BUFFER_SSBO);
	

	Mamuna_ShaderAttachBuffer(compShaderR, &targets, "targets", MAMUNA_BUFFER_SSBO);
	Mamuna_ShaderAttachBuffer(compShaderC, &targets, "targets", MAMUNA_BUFFER_SSBO);
	Mamuna_ShaderAttachBuffer(compShaderM, &targets, "targets", MAMUNA_BUFFER_SSBO);
	Mamuna_ShaderAttachBuffer(compShaderReset, &targets, "targets", MAMUNA_BUFFER_SSBO);
	Mamuna_ShaderAttachBuffer(compShaderChar, &targets, "targets", MAMUNA_BUFFER_SSBO);

	Mamuna_ShaderAttachBuffer(compShaderR, &timeBuff, "timeBuff", MAMUNA_BUFFER_SSBO);
	
	Mamuna_ShaderAttachBuffer(compShaderM, &buffDeltas, "deltas", MAMUNA_BUFFER_SSBO);
	Mamuna_ShaderAttachBuffer(compShaderChar, &charInfo, "charInfo", MAMUNA_BUFFER_SSBO);



	bool first = true;
	bool* prevKeys = calloc(MAMUNA_KEY_LAST, sizeof(bool));

	uint64_t prev = Mamuna_GetPerformanceCounter();
	uint64_t freq = Mamuna_GetPerformanceFrequency();
	uint32_t prevCharacter = 0;

	size_t frames = 0;
	float frameTime = 0;
	while(!Mamuna_WindowShouldClose(window)){
		float time = Mamuna_GetTime();
		uint64_t curr = Mamuna_GetPerformanceCounter();
		float delta = (float)(curr - prev) / (float)freq;
		prev = curr;

		{
			pos[0] = sinf(time) * RADIUS;
			pos[2] = cosf(time) * RADIUS;
			glm_lookat(pos, (vec3){0.f, 0.f, 0.f}, (vec3){0.f, 1.f, 0.f}, view);

			Mamuna_BufferSetElement(renderer, projPos, 1, 1, view);
			Mamuna_BufferSetElement(renderer, posCam, 0, 1, pos);

			Mamuna_BufferSetElement(renderer, timeBuff, 0, 1, &time);
			Mamuna_BufferSetElement(renderer, buffDeltas, 0, 1, &delta);
		}

		const bool* keys = Mamuna_GetGlobalKeyboardState();

		if(keys[MAMUNA_KEY_F2] && !prevKeys[MAMUNA_KEY_F2]){
			Mamuna_SetShader(renderer, compShaderReset);
			Mamuna_DispatchCompute(renderer, 1, 1, 5);
			prevCharacter = 0;
		}
		if(keys[MAMUNA_KEY_F3] && !prevKeys[MAMUNA_KEY_F3]){
			Mamuna_SetShader(renderer, compShaderR);
			Mamuna_DispatchCompute(renderer, 1, 1, 5);
			prevCharacter = 0;
		}
		if(keys[MAMUNA_KEY_F4] && !prevKeys[MAMUNA_KEY_F4]){
			Mamuna_SetShader(renderer, compShaderC);
			Mamuna_DispatchCompute(renderer, 1, 1, 5);
			prevCharacter = 0;
		}

		uint32_t character = Mamuna_GetCharacterInput();
		
		if(character){
			if(character != prevCharacter){
				Mamuna_SetShader(renderer, compShaderR);
				Mamuna_DispatchCompute(renderer, 1, 1, 5);

				prevCharacter = character;
				character -= 32;

				Mamuna_BufferSetElement(renderer, charInfo, 0, 1, &character);

				Mamuna_SetTextures(renderer, 1, &fontBitmap);
				Mamuna_SetShader(renderer, compShaderChar);

				Mamuna_DispatchCompute(renderer, 1, 1, 5);


			}
		}

		if(first){
			Mamuna_SetShader(renderer, compShaderReset);
			Mamuna_DispatchCompute(renderer, 1, 1, 5);

			first = false;
		}

		Mamuna_SetShader(renderer, compShaderM);
		Mamuna_DispatchCompute(renderer, 1, 1, 5);


		Mamuna_ClearRenderer(renderer, 0, 0, 0, 255);
		Mamuna_SetVAO(renderer, vao);
		Mamuna_SetModeDraw(renderer, MAMUNA_DRAW_POINTS, 30.f);
		Mamuna_SetShader(renderer, shader);
		Mamuna_SetTextures(renderer, 1, &sphere);
	
		Mamuna_DrawVertexes(renderer, 1, 2560, 0, 0, 0);

		Mamuna_RenderPresent(renderer);
		Mamuna_WindowSwapBuffers(window);
		++frames;
		frameTime += delta;
		if(frameTime >= 1.f){
			frameTime -= 1.f;
			char newTitle[64];
			sprintf(newTitle, "demo | FPS: %zu | FrameRate: %f", frames, delta);
			Mamuna_RenameWindow(window, newTitle);
			frames = 0;
		}

		memcpy(prevKeys, keys, sizeof(bool) * MAMUNA_KEY_LAST);


		Mamuna_PollEvents();
	}

	free(prevKeys);

	Mamuna_DestroyTexture(fontBitmap);
	Mamuna_DestroyTexture(sphere);

	Mamuna_DestroyShader(shader);
	Mamuna_DestroyShader(compShaderR);
	Mamuna_DestroyShader(compShaderC);
	Mamuna_DestroyShader(compShaderReset);
	Mamuna_DestroyShader(compShaderM);
	Mamuna_DestroyShader(compShaderChar);

	Mamuna_DestroyBuffer(buffDeltas);
	Mamuna_DestroyBuffer(targets);
	Mamuna_DestroyBuffer(posCam);
	Mamuna_DestroyBuffer(projPos);
	Mamuna_DestroyBuffer(vbo);
	Mamuna_DestroyBuffer(ebo);
	Mamuna_DestroyVAO(vao);

	Mamuna_DestroyRenderer(renderer);
	Mamuna_DestroyWindow(window);

	Mamuna_Quit();

	return 0;
}
