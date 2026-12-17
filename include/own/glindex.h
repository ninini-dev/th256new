#pragma once
#include <glad/glad.h>
//por seguridad hay que mantener los valores multiplos de 8
#define MAX_BULLET 15000
#define MAX_LASER 100
#define MAX_LASER_LENGTH 100
#define MAX_ENM 64
#define MAX_DROP 1024

namespace LaserRender {
	extern GLuint VBO, VAO, SHAD, TEX, U_LEN, U_HEAD, U_COLOR,SSBO;
	extern GLfloat* PTR;
}
namespace SpriteRender {
	extern GLuint VBO, VAO, SHAD, TEX_ETAMA, U_SPR, U_SCL, TEX_ENM,TEX_PL, TEX_DROP,TEX_ASCII;
}

extern float time_step;