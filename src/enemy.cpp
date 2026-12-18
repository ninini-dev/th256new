#include <own/enemy.h>
#include <own/bullet.h>
#include <own/glindex.h>
#include <GLFW/glfw3.h>
#include <own/random.h>
#include <own/player.h>
#include <own/drop.h>
#include <own/shooter.h>
#include <own/laser.h>
namespace Enemy {
	float x[MAX_ENM] = {};
	float y[MAX_ENM] = {};
	float mv_t[MAX_ENM] = {};
	float p0x[MAX_ENM] = {};
	float p0y[MAX_ENM] = {};
	int mv[MAX_ENM] = {};
	int mv_left[MAX_ENM] = {};
	int hp[MAX_ENM] = {};
	int sprite[MAX_ENM] = {};
	size_t sh_t[MAX_ENM] = {};
	uint8_t sh_r[MAX_ENM] = {};
	uint16_t sh_id[MAX_ENM] = {};
	uint8_t eid[MAX_ENM] = {};
	uint16_t count=0;
	uint8_t next_eid=1;
	uint16_t drop[MAX_ENM] = {};

	static const GLfloat u_sprite[128]{
	0,	0.9375,0.09375,0.0625,
	0,	0.75,0.09375,0.0625,
	};

	static const GLfloat u_scale[64]{
		0.09375,0.0625,
		0.09375,0.0625,
	};

	bool isAlive(uint8_t i, uint8_t e) {
		return eid[i] == e && eid[i]!=0;
	}
	void getPos(float& rx, float& ry, int i) {
		rx = x[i];
		ry = y[i];
	}
	void findNearest(float px, float py, uint8_t& bh_tar, uint8_t& bh_eid) {
		uint16_t n_i = 0;
		uint16_t n_eid = 0;
		float n_d2 = 10;
		for (size_t i = 0; i < count; i++)
		{
			float dx = x[i] - px;
			float dy = y[i] - py;
			float d2 = dx * dx + dy * dy;
			if (d2 < n_d2) {
				n_i = i;
				n_eid = eid[i];
				n_d2 = d2;
			}
		}
		bh_tar = n_i;
		bh_eid = n_eid;
	}

	void render() {
		glUniform4fv(SpriteRender::U_SPR, 32, u_sprite);
		glUniform2fv(SpriteRender::U_SCL, 32, u_scale);
		glBindTexture(GL_TEXTURE_2D, SpriteRender::TEX_ENM);

		int off = 16 * sizeof(GLfloat);
		int offSize = MAX_BULLET * sizeof(GLfloat);
		//pos x
		glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLfloat), x);
		//pos y
		off += offSize;
		glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLfloat), y);
		//dir
		off += offSize;
		GLuint uzero=0;
		glClearBufferSubData(GL_ARRAY_BUFFER, GL_R32UI, off, count * sizeof(GLuint), GL_RED_INTEGER, GL_UNSIGNED_INT, &uzero);
		//sprite
		off += offSize;
		glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLint), sprite);
		off += offSize;
		glClearBufferSubData(GL_ARRAY_BUFFER, GL_R32UI, off, count * sizeof(GLuint), GL_RED_INTEGER, GL_UNSIGNED_INT, &uzero);
		//draw
		glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, count);//IDK why (count+1) fails
	}
}
using namespace Enemy;
void new_enemy(float px,float py, EnemyData data) {
	x[count] = px;
	y[count] = py;
	p0x[count] = x[count];
	p0y[count] = y[count];
	mv[count] = 0;
	mv_left[count] = 2;
	mv_t[count] = 0;
	hp[count] = data.hp;
	eid[count]=next_eid++;
	drop[count] = data.drop;
	sh_id[count] = 1;
	sh_t[count] = 0;
	sh_r[count] = 0;
	sprite[count] = data.sprite;
	if (next_eid == 0) next_eid = 1;
	count++;
	
}

void del_enm(uint16_t i) {
	count--;
	x[i] = x[count];
	y[i] = y[count];
	p0x[i] = p0x[count];
	p0y[i] = p0y[count];
	mv[i] = mv[count];
	mv_left[i] = mv_left[count];
	mv_t[i] = mv_t[count];
	hp[i] = hp[count];
	eid[i] = eid[count];
	eid[count] = 0;
	sprite[i] = sprite[count];
	drop[i] = drop[count];
	sh_id[i] = sh_id[count];
	sh_t[i] = sh_t[count];
	sh_r[i] = sh_r[count];
}
#include <iostream>
void kill_enm(uint16_t i) {
	drop_items(drop[i], x[i], y[i]);
	del_enm(i);
}

float calc_bez(float t, float p[3]) {
	float c = 1 - t;
	return 0 * c * c * c + p[0] * c * c * t * 3.f + p[1] * c * t * t * 3.f + p[2] * t * t * t;
}
void enmSh(int i) {
	auto& data = sh_registry[0][sh_id[i]];

	if (sh_t[i] >= data.delay) {
		sh_t[i] = 0;
		for (size_t k = 0; k < data.bursts; k++)
		{
			for (size_t j = 0; j < data.amount; j++)
			{
				if (!data.bullet.isLaser) {
					new_etama(x[i], y[i],
						sh_r[i]
						+ data.spreadBullet * j
							+ data.spreadBurst * k,
							data.bullet);
				}
				else {
					new_laser(x[i],y[i],data.bullet);
				}
			}
		}

		sh_r[i] += data.rate;
	}
	sh_t[i]++;

}

void enemyLoop() {
	
	for (size_t i = 0; i < count; )
	{	
		if (Player::collide(x[i], y[i], 0.3f, hp[i])) {
			kill_enm(i);
			continue;
		}
		//movement

		mv_t[i] += time_step / mv_path_t[mv[i]];
		if (mv_t[i]>=1) {
			mv_left[i]--;

			if (mv_left[i] < 0) {
				del_enm(i);
				continue;
			}

			p0x[i] += mv_path_x[mv[i]][2];
			p0y[i] += mv_path_y[mv[i]][2];
			mv[i]++;
			mv_t[i] -= 1;
		}

		x[i] = p0x[i] + calc_bez(mv_t[i], mv_path_x[mv[i]]);
		y[i] = p0y[i] + calc_bez(mv_t[i], mv_path_y[mv[i]]);
		
		
		sprite[i] = (sprite[i] & 0xFFFF) | ((((sprite[i] >> 16) + 1) & 3) << 16);//index|offset

		enmSh(i);
		
		i++;
	}

	Enemy::render();
}
void Enemy::clear() {
	count = 0;
}