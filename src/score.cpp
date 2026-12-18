#include <cstdint>
#include <own/score.h>
#include <own/glindex.h>
#include <own/player.h>
namespace Score {
	uint16_t Power = 100, Hp, Bomb, Faith;
	uint64_t AcScore, HiScore;
}

using namespace Score;
void getItem(ScoreType type) {
	size_t points=0;
	switch (type)
	{
	case POWER_UP:
		Power+=100;
		if (Power > 400)Power = 400;
		points=500;
		break;
	case HP_FRAG:
		Hp += 40;
		points=500;
		break;
	case HP_UP:
		Hp += 120;
		points=1500;
		break;
	case BOMB_FRAG:
		Bomb += 40;
		points=500;
		break;
	case BOMB_UP:
		Bomb += 120;
		points=1500;
		break;
	case FULL:
		Power = 400;
		points=3000;
		break;
	case POWER:
		Power++;
		if (Power > 400)Power = 400;
		points=100;
		break;
	case FAITH:
		Faith+=10;
		points=Faith;
		break;
	default:
		break;
	}
	//TEMP TEST
	AcScore += points;
	newScoreText(pl_x,pl_y,points);
}
#include <glm/vec2.hpp>
using namespace glm;
#include <own/shader.h>
#include <own/texture.h>
#include <iostream>
//static char scoreFont[]="0123456789./,";
#include <string>
namespace Particle {
#define MAX_PARTICLES 1024
float x[MAX_PARTICLES]={};
float y[MAX_PARTICLES]={};
GLuint c[MAX_PARTICLES]={};
float a[MAX_PARTICLES]={};
size_t count=0;
}
using namespace Particle;
#include <string>
void newScoreText(float px, float py, size_t value) {
	float offX = 0, acum=0;
	do {
		if (count >= MAX_PARTICLES) return;

		x[count] = px + offX;
		y[count] = py;
		c[count] = (value % 10) << 16;
		a[count] = 0;

		acum++;
		offX -= 24.0f / 800.0f;
		value /= 10;
		count++;

	} while (value > 0);
	for (int j=0;j<acum;j++)
		x[count-1-j] += (acum-1)*24.0*.5/800.0;

}
void delP(size_t i) {
	count--;
	x[i] = x[count];
	y[i] = y[count];
	c[i] = c[count];
	a[i] = a[count];
}
void WIPDRAW2() {

	static const GLfloat u_sprite[128] {
		0,	0, 16.0/512.0,16.0/512.0,
	};
	static const GLfloat u_scale[64] {
		24.0/800.0,24.0/800.0,
	};
	glBindTexture(GL_TEXTURE_2D, SpriteRender::TEX_ASCII);
	glUniform4fv(SpriteRender::U_SPR, 32,u_sprite);
	glUniform2fv(SpriteRender::U_SCL, 32,u_scale);

	static char pickUpFont[]="0123456789";

	for (int i=0; i < count;) {
		y[i]+=time_step*0.25;
		a[i]+=time_step*2;
		if (a[i]>=1) {
			delP(i);
			continue;
		}
		i++;
	}
	//pos x
	int off = 16 * sizeof(GLfloat);
	int offSize = MAX_BULLET * sizeof(GLfloat);
	glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLfloat), x);
	//pos y
	off += offSize;
	glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLfloat), y);
	off += offSize;
	GLuint uzero=0;
	glClearBufferSubData(GL_ARRAY_BUFFER, GL_R32UI, off + sizeof(GLuint), count * sizeof(GLuint), GL_RED_INTEGER, GL_UNSIGNED_INT, &uzero);
	//sprite
	off += offSize;
	glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLint), c);
	//sprite
	off += offSize;
	glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLfloat), a);
	glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, count);//IDK why (count+1) fails

}
#include <own/random.h>
void uiLoop() {

	//newP(getRandomRange(-.5,.5),getRandomRange(-.5,.5),169);

	WIPDRAW2();
	//uiDraw();
	//WIPDRAW();
}