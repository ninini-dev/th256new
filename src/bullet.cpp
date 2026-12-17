#include <own/bullet.h>
#include <own/glindex.h>
#include <GLFW/glfw3.h>
#include <own/nmath.h>
namespace Bullet {
	float x[MAX_BULLET] = {};
	float y[MAX_BULLET] = {};
	float speed[MAX_BULLET] = {};
	GLuint dir[MAX_BULLET] = {};
	int sprite[MAX_BULLET] = {};
	uint16_t count;

	static const GLfloat u_sprite[128]{
		0,	0.9375	,0.0625	,0.0625,
		0,	0.875	,0.0625	,0.0625,
		0,	0.8125	,0.0625	,0.0625,
		0,	0.75	,0.0625	,0.0625,
		0,	0.6875	,0.0625	,0.0625,
		0,	0.625	,0.0625	,0.0625,
		0,	0.5625	,0.0625	,0.0625,
		0,	0.5		,0.0625	,0.0625,
		0,	0.4375	,0.0625	,0.0625,
		0,	0.375	,0.0625	,0.0625,
		0,	0.3125	,0.0625	,0.0625,
		0,	0.25	,0.0625	,0.0625,
		0,	0.1875	,0.0625	,0.0625,
		0,	0.125	,0.0625	,0.0625,
		0,	0.0625	,0.0625	,0.0625,
		0,	0		,0.0625	,0.0625,
	};

	static const GLfloat u_scale[64] {
		0.0625	,0.0625,
		0.0625	,0.0625,
	};

	void render() {
		glUniform4fv(SpriteRender::U_SPR, 32, (const GLfloat*)u_sprite);
		glUniform4fv(SpriteRender::U_SCL, 16, (const GLfloat*)u_scale);
		glBindTexture(GL_TEXTURE_2D, SpriteRender::TEX_ETAMA);


		int off = 16 * sizeof(GLfloat);
		int offSize = MAX_BULLET * sizeof(GLfloat);
		
		//pos x
		glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLfloat), x);
		//pos y
		off += offSize;
		glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLfloat), y);
		off += offSize;
		//glBufferSubData(GL_ARRAY_BUFFER, off, sizeof(GLuint), &u0d);
		glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLuint), dir);
		//sprite
		off += offSize;
		glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLint), sprite);
		//sprite
		off += offSize;
		//draw	
		glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, count);//IDK why (count+1) fails
	}

	void clear() {
		count = 0;
	}
}
#include <iostream>
using namespace Bullet;

void new_etama(float px, float py,uint8_t pdir,BulletData data) {
	if (count >= MAX_BULLET) return;
	x[count] = px;
	y[count] = py;
	dir[count] = pdir;
	speed[count] = data.speed;
	//sprite[i] = (sprite[i] & 0xFFFF) | ((((sprite[i] >> 16) + 1) & 3) << 16);//index|offset
	sprite[count] = (data.type & 0xFFFF) | (data.color << 16);
	count++;
}
void del_etama(uint16_t i) {
	count--;
	x[i] = x[count];
	y[i] = y[count];
	dir[i] = dir[count];
	speed[i] = speed[count];
	sprite[i] = sprite[count];
}
void bulletLoop() {
	for (size_t i = 0; i < count; )
	{
		y[i] +=n_cos(dir[i])*speed[i]*time_step;
		x[i] += n_sin(dir[i]) * speed[i] * time_step;

		if (x[i] > 1 || y[i] > 1 || x[i] < -1 || y[i] < -1) {
			del_etama(i);
			continue;
		}
		i++;
	}

	Bullet::render();
}

