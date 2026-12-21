#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#define STB_TRUETYPE_IMPLEMENTATION
#include <stb_truetype.h>

#define TINYGLTF3_IMPLEMENTATION
#define TINYGLTF3_ENABLE_FS
#include <tiny_gltf_v3.h>

#include <Mamuna.h>
#include <stdio.h>

typedef struct Mamuna_Image {
	unsigned char* pixels;
	int w, h;
	int channels;
} Mamuna_Image;

typedef struct Mamuna_Font {
	Mamuna_Image* image;
	stbtt_packedchar* charData;
	size_t count;
	int sizeFont;
} Mamuna_Font;

char* Mamuna_LoadFile(const char* path, size_t* bytes){
	if(!path && (path[0] == EOF || path[0] == '\0')){
		return NULL;
	}

	FILE* file = fopen(path, "rb");
	if(!file) return NULL;
	fseek(file, 0, SEEK_END);

	size_t len = ftell(file);
	if(len == 0){
		fclose(file);
		return NULL;
	}

	char* buff = malloc(sizeof(char) * (len + 1));
	buff[len] = '\0';
	
	rewind(file);
	fread(buff, sizeof(char), len, file);
	if(bytes)
		*bytes = len;

	fclose(file);

	return buff;
}

Mamuna_Image* Mamuna_CreateImage(unsigned char* pixels, int w, int h, int channels){
	Mamuna_Image* image = malloc(sizeof(Mamuna_Image));

	image->pixels = malloc(sizeof(unsigned char) * w * h * channels);
	memcpy(image->pixels, pixels, sizeof(unsigned char) * w * h * channels);
	image->w = w;
	image->h = h;
	image->channels = channels;

	return image;
}

Mamuna_Image* Mamuna_LoadImageFromMem(const unsigned char* buffer, size_t bytes){
	if(!buffer) return NULL;
	Mamuna_Image* image = malloc(sizeof(Mamuna_Image));

	image->pixels = stbi_load_from_memory(buffer, bytes, &image->w, &image->h,
			&image->channels, 0);

	return image;
	
}

Mamuna_Image* Mamuna_LoadImage(const char* path){
	if(!path) return NULL;
	Mamuna_Image* image = malloc(sizeof(Mamuna_Image));
	image->pixels = stbi_load(path, &image->w, &image->h, &image->channels, 0);

	return image;
}

void Mamuna_UnloadImage(Mamuna_Image* image){
	stbi_image_free(image->pixels);
	free(image);
}

Mamuna_Font* Mamuna_LoadFont(const char* path, int pixelHeight, size_t countChars){
	if(!path){
		return NULL;
	}

	FILE* file = fopen(path, "rb");
	if(!file) return NULL;
	fseek(file, 0, SEEK_END);

	size_t len = ftell(file);
	if(len == 0){
		fclose(file);
		return NULL;
	}	

	unsigned char* buff = malloc(sizeof(unsigned char) * (len + 1));
	buff[len] = '\0';
	
	rewind(file);
	fread(buff, sizeof(unsigned char), len, file);

	fclose(file);
	Mamuna_Font* font = malloc(sizeof(Mamuna_Font));
	font->image = malloc(sizeof(Mamuna_Image));
	font->image->pixels = calloc(2048 * 2048, sizeof(unsigned char));
	font->image->w = 2048;
	font->image->h = 2048; 
	font->charData = calloc(countChars, sizeof(stbtt_packedchar));
	

	stbtt_pack_context spc;
	int res = stbtt_PackBegin(&spc, font->image->pixels, font->image->w, font->image->h,
			0, 1, NULL);
	if(!res){

		return NULL;
	}

	stbtt_PackSetOversampling(&spc, 2, 2);


	res = stbtt_PackFontRange(&spc, buff, 0, pixelHeight, 32, countChars, font->charData);
	if(!res){

		return NULL;
	}	

	stbtt_PackEnd(&spc);
	font->sizeFont = pixelHeight;
	font->image->channels = 1;
	font->count = countChars;
	free(buff);
	return font;
}

void Mamuna_DestroyFont(Mamuna_Font* font){
	if(!font) return;
	free(font->image->pixels);
	free(font->image);
	free(font->charData);
	free(font);
}

Mamuna_Image* Mamuna_FontGetBitmap(Mamuna_Font* font){
	return font->image;
}

void Mamuna_FontGetUVsChar(Mamuna_Font* font, char32_t c, float* cursorX, float sizeFont, float baselineY, vec4 uv, vec4 pos){
	int index = c - 32;	
	if(font->count <= index || index < 0) return;
	stbtt_packedchar* glyph = &font->charData[index];
	
	uv[0] = (float)glyph->x0 / 2048.f;
	uv[1] = (float)glyph->y0 / 2048.f;
	uv[2] = (float)glyph->x1 / 2048.f;
	uv[3] = (float)glyph->y1 / 2048.f;

	pos[0] = *cursorX + (sizeFont * glyph->xoff);
	pos[1] = baselineY + (sizeFont * glyph->yoff);
	pos[2] = *cursorX + (sizeFont * glyph->xoff2) - pos[0];
	pos[3] = baselineY + (sizeFont * glyph->yoff2) - pos[1];

	*cursorX += (glyph->xadvance * sizeFont);
}

float Mamuna_FontGetSizeXChar(Mamuna_Font* font, char32_t c, float sizeFont){
	if(!font || c < 32) return 0.f;
	return font->charData[c - 32].xadvance * sizeFont; 
}

int Mamuna_FontGetSizeYFont(Mamuna_Font* font, float sizeFont){
	if(!font) return 0;
	return font->sizeFont * sizeFont;
}

void Mamuna_GetImageSize(Mamuna_Image* image, int* w, int* h){
	if(!image) return;
	*w = image->w;
	*h = image->h;
}

int Mamuna_GetImageChannels(Mamuna_Image* image){
	if(!image) return 0;
	return image->channels;
}

unsigned char* Mamuna_GetImagePixels(Mamuna_Image* image){
	if(!image) return NULL;
	return image->pixels;
}

static MAMUNA_ENUM getMamunaCompType(int comp){
	switch(comp){
		case TG3_COMPONENT_TYPE_BYTE:
			return MAMUNA_BYTE;
		case TG3_COMPONENT_TYPE_UNSIGNED_BYTE:
			return MAMUNA_UNSIGNED_BYTE;
		case TG3_COMPONENT_TYPE_SHORT:
			return MAMUNA_SHORT;
		case TG3_COMPONENT_TYPE_UNSIGNED_SHORT:
			return MAMUNA_UNSIGNED_SHORT;
		case TG3_COMPONENT_TYPE_INT:
			return MAMUNA_INT;
		case TG3_COMPONENT_TYPE_UNSIGNED_INT:
			return MAMUNA_UNSIGNED_INT;
		case TG3_COMPONENT_TYPE_FLOAT:
			return MAMUNA_FLOAT;
		case TG3_COMPONENT_TYPE_DOUBLE:
			return MAMUNA_DOUBLE;
		case TG3_TYPE_VEC2:
			return MAMUNA_VEC2;
		case TG3_TYPE_VEC3:
			return MAMUNA_VEC3;
		case TG3_TYPE_VEC4:
			return MAMUNA_VEC4;
		case TG3_TYPE_MAT2:
			return MAMUNA_MAT2;
		case TG3_TYPE_MAT3:
			return MAMUNA_MAT3;
		case TG3_TYPE_MAT4:
			return MAMUNA_MAT4;
		case TG3_TYPE_SCALAR:
			return MAMUNA_SCALAR;
		default:
			return MAMUNA_INVALID_ENUM;
	}
}

Mamuna_Mesh* Mamuna_LoadMeshes(const char* path, size_t* count){
	if(!path || !count) return NULL;
	
	tg3_parse_options opts;
	tg3_error_stack errors;
	tg3_model model;

	tg3_parse_options_init(&opts);
	tg3_error_stack_init(&errors);

	tg3_error_code err = tg3_parse_file(&model, &errors, path, strlen(path), &opts);
	if(err != TG3_OK){
		for(uint32_t i = 0; i < errors.count; ++i){
			printf("[%d]ERR:%d:%s PATH: %s\n", errors.entries[i].severity ,errors.entries[i].code,
					errors.entries[i].message ? errors.entries[i].message : "(null)",
					errors.entries[i].json_path ? errors.entries[i].json_path : "(null)");
		}
	}
	if(!model.meshes_count){
		tg3_model_free(&model);
		tg3_error_stack_free(&errors);
		printf("NOT FOUND MESHES IN %s\n", path);
		return NULL;
	}

	Mamuna_Mesh* meshes = calloc(model.meshes_count, sizeof(Mamuna_Mesh));
	for(uint32_t i = 0; i < model.meshes_count; ++i){
		const tg3_mesh* mesh = &model.meshes[i];
		meshes[i].name = calloc(mesh->name.len + 1, sizeof(char));
		memcpy(meshes[i].name, mesh->name.data, mesh->name.len * sizeof(char));
		meshes[i].prims = calloc(mesh->primitives_count, sizeof(Mamuna_Primitive));
		meshes[i].countPrims = mesh->primitives_count;
		for(uint32_t j = 0; j < mesh->primitives_count; ++j){
			const tg3_primitive* prim = &mesh->primitives[j];
			meshes[i].prims[j].attrs = calloc(prim->attributes_count, sizeof(Mamuna_Attribute));
			meshes[i].prims[j].countAttrs = prim->attributes_count;
			if(prim->indices != -1){
				const tg3_accessor* acc = &model.accessors[prim->indices];
				meshes[i].prims[j].typeIndices = getMamunaCompType(acc->component_type);
				meshes[i].prims[j].countI = acc->count;
				meshes[i].prims[j].indices = calloc(acc->count, tg3_component_size(acc->component_type) * 
						tg3_num_components(acc->type));

				const tg3_buffer_view* bv = &model.buffer_views[acc->buffer_view];
				const tg3_buffer* buff = &model.buffers[bv->buffer];
				const uint8_t* target = buff->data.data + bv->byte_offset + acc->byte_offset;
				if(bv->byte_stride){
					for(size_t k = 0; k < acc->count; ++k){
						memcpy(meshes[i].prims[j].indices + 
								(k * tg3_component_size(acc->component_type) * 
								 tg3_num_components(acc->type)),
								 target + 
								 (k * bv->byte_stride),
								 tg3_component_size(acc->component_type) *
								 tg3_num_components(acc->type));
					}
				} else {
					memcpy(meshes[i].prims[j].indices, target, tg3_component_size(acc->component_type) *
							tg3_num_components(acc->type) * acc->count);
				}	
			}


			for(uint32_t k = 0; k < prim->attributes_count; ++k){
				switch(prim->attributes[k].key.data[0]){
					case 'P':
						meshes[i].prims[j].attrs[k].typeAttr = MAMUNA_ATTRIBUTE_POS;
						break;
					case 'N':
						meshes[i].prims[j].attrs[k].typeAttr = MAMUNA_ATTRIBUTE_NORMAL;
						break;
					case 'T':
						switch(prim->attributes[k].key.data[1]){
							case 'E':
								meshes[i].prims[j].attrs[k].typeAttr =
									MAMUNA_ATTRIBUTE_TEXCOORD;
								meshes[i].prims[j].attrs[k].index = 
									atoi(prim->attributes[k].key.data + 9);
								break;
							case 'A':
								meshes[i].prims[j].attrs[k].typeAttr = 
									MAMUNA_ATTRIBUTE_TANGENT;
								break;
							default:
								break;
						}
						break;
					case 'C':
						meshes[i].prims[j].attrs[k].typeAttr = MAMUNA_ATTRIBUTE_COLOR;
						meshes[i].prims[j].attrs[k].index = 
							atoi(prim->attributes[k].key.data + 6);
						break;
					case 'J':
						meshes[i].prims[j].attrs[k].typeAttr = MAMUNA_ATTRIBUTE_JOINTS;
						meshes[i].prims[j].attrs[k].index = 
							atoi(prim->attributes[k].key.data + 7);
						break;
					case 'W':
						meshes[i].prims[j].attrs[k].typeAttr = MAMUNA_ATTRIBUTE_WEIGHTS;
						meshes[i].prims[j].attrs[k].index = 
							atoi(prim->attributes[k].key.data + 8);
						break;
					default:
						break;
				}
				const tg3_accessor* acc = &model.accessors[prim->attributes[k].value];
				meshes[i].prims[j].attrs[k].compType = getMamunaCompType(acc->component_type);
				meshes[i].prims[j].attrs[k].count = acc->count;
				meshes[i].prims[j].attrs[k].data = calloc(acc->count, 
						tg3_component_size(acc->component_type) *
						tg3_num_components(acc->type));
				meshes[i].prims[j].attrs[k].type = getMamunaCompType(acc->type);
				const tg3_buffer_view* bv = &model.buffer_views[acc->buffer_view];
				const tg3_buffer* buff = &model.buffers[bv->buffer];
				const uint8_t* target = buff->data.data + bv->byte_offset + acc->byte_offset;
				if(bv->byte_stride){
					for(size_t k = 0; k < acc->count; ++k){
						memcpy(meshes[i].prims[j].attrs[k].data + 
								(k * tg3_component_size(acc->component_type) * 
								 tg3_num_components(acc->type)),
								 target + 
								 (k * bv->byte_stride),
								 tg3_component_size(acc->component_type) *
								 tg3_num_components(acc->type));
					}
				} else {
					memcpy(meshes[i].prims[j].attrs[k].data, target,
						tg3_component_size(acc->component_type) *
						tg3_num_components(acc->type) * acc->count);
				}	
			}
		}
	}	
	*count = model.meshes_count;

	tg3_model_free(&model);
	tg3_error_stack_free(&errors);
	return meshes;
}

Mamuna_Mesh* Mamuna_LoadMesh(const char* path, const char* id){
	if(!path || !id) return NULL;
	
	tg3_parse_options opts;
	tg3_error_stack errors;
	tg3_model model;

	tg3_parse_options_init(&opts);
	tg3_error_stack_init(&errors);

	tg3_error_code err = tg3_parse_file(&model, &errors, path, strlen(path), &opts);
	if(err != TG3_OK){
		for(uint32_t i = 0; i < errors.count; ++i){
			printf("[%d]ERR:%d:%s PATH: %s\n", errors.entries[i].severity ,errors.entries[i].code,
					errors.entries[i].message ? errors.entries[i].message : "(null)",
					errors.entries[i].json_path ? errors.entries[i].json_path : "(null)");
		}
	}
	if(!model.meshes_count){
		tg3_model_free(&model);
		tg3_error_stack_free(&errors);
		printf("NOT FOUND MESHES IN %s\n", path);
		return NULL;
	}
	uint32_t i;
	bool isFound = false;
	for(i = 0; i < model.meshes_count; ++i){
		if(strcmp(id, model.meshes[i].name.data) == 0){
			isFound = true;
			break;
		}
	}

	if(!isFound){
		printf("Not Found %s\n", id);
		return NULL;
	}

	Mamuna_Mesh* Mmesh = calloc(1, sizeof(Mamuna_Mesh));
	const tg3_mesh* mesh = &model.meshes[i];
	Mmesh->name = calloc(mesh->name.len, sizeof(char));
	memcpy(Mmesh->name, mesh->name.data, sizeof(char) * mesh->name.len);

	Mmesh->prims = calloc(mesh->primitives_count, sizeof(Mamuna_Primitive));
	Mmesh->countPrims = mesh->primitives_count;
	for(uint32_t j = 0; j < mesh->primitives_count; ++j){
		const tg3_primitive* prim = &mesh->primitives[j];
		Mmesh->prims[j].attrs = calloc(prim->attributes_count, sizeof(Mamuna_Attribute));
		Mmesh->prims[j].countAttrs = prim->attributes_count;
		if(prim->indices != -1){
			const tg3_accessor* acc = &model.accessors[prim->indices];
			Mmesh->prims[j].typeIndices = getMamunaCompType(acc->component_type);
			Mmesh->prims[j].countI = acc->count;
			Mmesh->prims[j].indices = calloc(acc->count, tg3_component_size(acc->component_type) * 
					tg3_num_components(acc->type));
			const tg3_buffer_view* bv = &model.buffer_views[acc->buffer_view];
			const tg3_buffer* buff = &model.buffers[bv->buffer];
			const uint8_t* target = buff->data.data + bv->byte_offset + acc->byte_offset;
			if(bv->byte_stride){
				for(size_t k = 0; k < acc->count; ++k){
					memcpy(Mmesh->prims[j].indices + 
							(k * tg3_component_size(acc->component_type) * 
							 tg3_num_components(acc->type)),
							 target + 
							 (k * bv->byte_stride),
							 tg3_component_size(acc->component_type) *
							 tg3_num_components(acc->type));
				}
			} else {
				memcpy(Mmesh->prims[j].indices, target, tg3_component_size(acc->component_type) *
						tg3_num_components(acc->type) * acc->count);
			}	
		}


		for(uint32_t k = 0; k < prim->attributes_count; ++k){
			switch(prim->attributes[k].key.data[0]){
				case 'P':
					Mmesh->prims[j].attrs[k].typeAttr = MAMUNA_ATTRIBUTE_POS;
					break;
				case 'N':
					Mmesh->prims[j].attrs[k].typeAttr = MAMUNA_ATTRIBUTE_NORMAL;
					break;
				case 'T':
					switch(prim->attributes[k].key.data[1]){
						case 'E':
							Mmesh->prims[j].attrs[k].typeAttr =
								MAMUNA_ATTRIBUTE_TEXCOORD;
							Mmesh->prims[j].attrs[k].index = 
								atoi(prim->attributes[k].key.data + 9);
							break;
						case 'A':
							Mmesh->prims[j].attrs[k].typeAttr = 
								MAMUNA_ATTRIBUTE_TANGENT;
							break;
						default:
							break;
					}
					break;
				case 'C':
					Mmesh->prims[j].attrs[k].typeAttr = MAMUNA_ATTRIBUTE_COLOR;
					Mmesh->prims[j].attrs[k].index = 
						atoi(prim->attributes[k].key.data + 6);
					break;
				case 'J':
					Mmesh->prims[j].attrs[k].typeAttr = MAMUNA_ATTRIBUTE_JOINTS;
					Mmesh->prims[j].attrs[k].index = 
						atoi(prim->attributes[k].key.data + 7);
					break;
				case 'W':
					Mmesh->prims[j].attrs[k].typeAttr = MAMUNA_ATTRIBUTE_WEIGHTS;
					Mmesh->prims[j].attrs[k].index = 
						atoi(prim->attributes[k].key.data + 8);
					break;
				default:
					break;
			}
			const tg3_accessor* acc = &model.accessors[prim->attributes[k].value];
			Mmesh->prims[j].attrs[k].compType = getMamunaCompType(acc->component_type);
			Mmesh->prims[j].attrs[k].count = acc->count;
			Mmesh->prims[j].attrs[k].data = calloc(acc->count, 
					tg3_component_size(acc->component_type) *
					tg3_num_components(acc->type));
			Mmesh->prims[j].attrs[k].type = getMamunaCompType(acc->type);
			const tg3_buffer_view* bv = &model.buffer_views[acc->buffer_view];
			const tg3_buffer* buff = &model.buffers[bv->buffer];
			const uint8_t* target = buff->data.data + bv->byte_offset + acc->byte_offset;
			if(bv->byte_stride){
				for(size_t k = 0; k < acc->count; ++k){
					memcpy(Mmesh->prims[j].attrs[k].data + 
							(k * tg3_component_size(acc->component_type) * 
							 tg3_num_components(acc->type)),
							 target + 
							 (k * bv->byte_stride),
							 tg3_component_size(acc->component_type) *
							 tg3_num_components(acc->type));
				}
			} else {
				memcpy(Mmesh->prims[j].attrs[k].data, target,
					tg3_component_size(acc->component_type) *
					tg3_num_components(acc->type) * acc->count);
			}	
		}
	}
} //if id == '*'
void Mamuna_DestroyMesh(Mamuna_Mesh* mesh){
	if(!mesh) return;

	if(mesh->name) free(mesh->name);
	if(mesh->prims){
		for(size_t i = 0; i < mesh->countPrims; ++i){
			if(mesh->prims[i].attrs){
				for(size_t j = 0; j < mesh->prims[i].countAttrs; ++j){
					if(mesh->prims[i].attrs[j].data)
						free(mesh->prims[i].attrs[j].data);
				}
				free(mesh->prims[i].attrs);
			}
			if(mesh->prims[i].indices) free(mesh->prims[i].indices);
		}
		free(mesh->prims);
	}
	free(mesh);
}

size_t Mamuna_GetNumComponents(MAMUNA_ENUM type){
	switch(type){
		case MAMUNA_VEC2:
			return 2;
		case MAMUNA_VEC3:
			return 3;
		case MAMUNA_VEC4:
			return 4;
		case MAMUNA_MAT2:
			return 4;
		case MAMUNA_MAT3:
			return 9;
		case MAMUNA_MAT4:
			return 16;
		case MAMUNA_SCALAR:
			return 1;
	}

	return 0;
}

size_t Mamuna_GetComponentSize(MAMUNA_ENUM comp){
	switch(comp){
		case MAMUNA_FLOAT:
			return sizeof(float);
		case MAMUNA_DOUBLE:
			return sizeof(double);
		case MAMUNA_BYTE:
			return sizeof(int8_t);
		case MAMUNA_SHORT:
			return sizeof(int16_t);
		case MAMUNA_INT:
			return sizeof(int32_t);
		case MAMUNA_UNSIGNED_BYTE:
			return sizeof(uint8_t);
		case MAMUNA_UNSIGNED_SHORT:
			return sizeof(uint16_t);
		case MAMUNA_UNSIGNED_INT:
			return sizeof(uint32_t);

	}
	return 0;
}
