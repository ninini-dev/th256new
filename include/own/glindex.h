#pragma once
#include <glad/glad.h>
//por seguridad hay que mantener los valores multiplos de 8
#define MAX_BULLET 15000
#define MAX_LASER 100
#define MAX_LASER_LENGTH 100
#define MAX_ENM 64
#define MAX_DROP 1024
#define N_PI 3.1415926535

namespace LaserRender {
	extern GLuint VBO, VAO, SHAD, TEX, U_LEN, U_HEAD, U_COLOR,U_TEXW,SSBO,U_OFF;
	extern GLfloat* PTR;
}
namespace SpriteRender {
	extern GLuint VBO, VAO, SHAD, TEX_ETAMA, U_SPR, U_SCL, TEX_ENM,TEX_PL, TEX_DROP,TEX_ASCII;
}
namespace BossRender {
	extern GLuint TEX_LIFE_BAR, TEX_BOSS;
	void setTexture(int i);
}
namespace RenderFunc {
	void SetX(float* value,size_t count, bool clearMode=false);
	void SetY(float* value,size_t count, bool clearMode=false);
	void SetDir(float* value,size_t count, bool clearMode=false);
	void SetSprite(int* value,size_t count, bool clearMode=false);
	void SetAlpha(float* value,size_t count, bool clearMode=false);
	void SetScale(float* value,size_t count, bool clearMode=false);
	void Draw(size_t count);


}
extern float time_step;