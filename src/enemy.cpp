#include <algorithm>
#include <own/enemy.h>
#include <own/bullet.h>
#include <own/glindex.h>
#include <GLFW/glfw3.h>
#include <own/random.h>
#include <own/player.h>
#include <own/drop.h>
#include <own/shooter.h>
#include <own/laser.h>

#include "boss.h"
#include "vec2.hpp"
#include <iostream>
#include <ecl.h>
namespace Enemy
{
	float x[MAX_ENM] = {};
	float y[MAX_ENM] = {};
	float old_x[MAX_ENM] = {};
	float old_y[MAX_ENM] = {};
	float mv_t[MAX_ENM] = {};
	float p0x[MAX_ENM] = {};
	float p0y[MAX_ENM] = {};
	MovePath* mv[MAX_ENM] = {};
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
	size_t yy_count=0;
	float yy_x[MAX_ENM]={};
	float yy_y[MAX_ENM]={};
	int yy_sprite[MAX_ENM] = {};
	float vs_x[MAX_ENM*5] = {};
	float vs_y[MAX_ENM*5] = {};
	int vs_sprite[MAX_ENM*5] = {};
	float vs_scale[MAX_ENM*5] = {};
	size_t vs_count=0;
	int ecl_i[MAX_ENM]={};

	static const GLfloat u_sprite[128]{
		0,	0.9375,0.09375,0.0625,	//BLUE MAID
		0,	0.75,0.09375,0.0625,	//RED MAID
		0.5,0.3125,0.0625,0.0625,	//BLUE LIL
		0.75,0.3125,0.0625,0.0625,	//RED LIL
		0.5,0.125,0.0625,0.0625,		//GREEN LIL
		0.75,0.125,0.0625,0.0625,	//YELLOW LIL
		0.625,0.90625,0.09375,0.09375, //RED PONY
		0.625,0.625,0.09375,0.09375,	//BLUE PONY
		0,0.25,0.125,0.125, //SUN
		0,0.5625,0.0625,0.0625,
		0,0.5,0.0625,0.0625,
		0,0.4375,0.0625,0.0625,
		0,0.375,0.0625,0.0625,
		0.375,1-0.0625,0.0625,0.0625,
		0.375,1-2*0.0625,0.0625,0.0625,
		0.375,1-3*0.0625,0.0625,0.0625,
		//0.25,0.5625,0.0625,0.0625, //yy
		//0,0.5,0.0625,0.0625, //yy orb
		//0.25,0.5,0.0625,0.0625, //yy circle
		//RED FIRE
		//GREEN FIRE
		//BLUE FIRE
		//YELLOW FIRE
		//YY
		//YYCICLE
		//YY ORBS

	};

	static const GLfloat u_scale[64]{
		0.09375,0.0625,
		0.09375,0.0625,
		0.0625,0.0625,
		0.1,0.1,
		0.0625,0.0625,
		0.0625,0.0625,
		.09375,.09375,
		.09375,.09375,
		0.125,0.125,
		0.0625,0.0625,
		0.0625,0.0625,
		0.0625,0.0625,
		0.0625,0.0625,
		0.0625,0.0625,
		0.0625,0.0625,
		0.0625,0.0625,
		//0.0625,0.0625,
		//0.0625,0.0625,
		//0.0625,0.0625,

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
		for (size_t i = 0; i < count+Boss::getCount(); i++)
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
	void rendFary() {
		RenderFunc::SetX(x,count);
		RenderFunc::SetY(y,count);
		float ufloat=0;
		RenderFunc::SetDir(&ufloat,count,true);
		RenderFunc::SetSprite(sprite,count);
		GLfloat fzero=0;
		RenderFunc::SetAlpha(&fzero,count,true);
		RenderFunc::Draw(count);
	}
	void rendYY() {
		RenderFunc::SetX(yy_x,yy_count);
		RenderFunc::SetY(yy_y,yy_count);
		static float fdir = 0;
		fdir+=2*time_step;
		RenderFunc::SetDir(&fdir,count,true);
		RenderFunc::SetSprite(yy_sprite,count);
		RenderFunc::Draw(yy_count);
		for (size_t i = 0; i < yy_count; i++)
			yy_sprite[i]++;
		RenderFunc::SetSprite(yy_sprite,yy_count);
		RenderFunc::Draw(yy_count);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);
		static float fdir2 = 0;
		fdir2-=time_step;
		RenderFunc::SetDir(&fdir2,yy_count,true);
		GLfloat sc=1;
		RenderFunc::SetScale(&sc,yy_count,true);
		RenderFunc::Draw(yy_count);
	}
	void rendVS() {
		//VS FIRE
		RenderFunc::SetX(vs_x,vs_count);
		RenderFunc::SetY(vs_y,vs_count);
		RenderFunc::SetSprite(vs_sprite,vs_count);
		RenderFunc::SetScale(vs_scale,vs_count);
		RenderFunc::Draw(vs_count);
	}
	void render() {
		glUniform4fv(SpriteRender::U_SPR, 32, u_sprite);
		glUniform2fv(SpriteRender::U_SCL, 32, u_scale);
		glBindTexture(GL_TEXTURE_2D, SpriteRender::TEX_ENM);

		rendYY();
		rendVS();
		GLfloat fzero=0;
		RenderFunc::SetScale(&fzero,std::max(yy_count,vs_count),true);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		rendFary();


}
}
using namespace Enemy;

void new_enemy(float px,float py, EnemyData data, std::vector<MovePath>& mv_input, int i) {
	x[count] = px;
	y[count] = py;
	old_x[count]=px;
	old_y[count]=py;
	p0x[count] = x[count];
	p0y[count] = y[count];
	ecl_i[count]=i;
	mv[count] = mv_input.data();
	mv_left[count] = mv_input.size();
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
	old_x[i]=x[i];
	old_y[i]=y[i];
	p0x[i] = p0x[count];
	p0y[i] = p0y[count];
	ecl_i[i]=ecl_i[count];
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
void kill_enm(uint16_t i) {
	drop_items(drop[i], x[i], y[i]);
	del_enm(i);
}

void enmSh(int i) {
	auto& data = sh_registry[0][sh_id[i]];

	if (sh_t[i] >= data.delay) {
		sh_t[i] = 0;
		for (size_t k = 0; k < data.bursts; k++)
		{
			for (size_t j = 0; j < data.amount; j++)
			{
				float ag=sh_r[i] + data.spreadBullet * (j-(float)(data.amount-1)/2.0)
							+ data.spreadBurst * (k-(float)(data.bursts-1)/2.0);
				if (data.aimed)
					ag += atan2(pl_x - x[i], pl_y - y[i]);
				if (!data.bullet.isLaser)
					new_etama(x[i], y[i],ag,data.bullet);

				else {
					new_laser(x[i],y[i],data.bullet);
				}
			}
		}

		sh_r[i] += data.rate;
	}
	sh_t[i]++;

}
void newVsP(float px,float py,int s) {
	if (!(vs_count<MAX_ENM*5))return;
	float rx,ry;
	getRandomDirection(rx,ry);
	vs_x[vs_count] =px+rx*.01;
	vs_y[vs_count] =py+ry*.01;
	vs_scale[vs_count]=0;
	vs_sprite[vs_count]=s & 0xFFFF;
	vs_count++;
}
void delVsP(int i) {
	vs_count--;
	vs_x[i]=vs_x[vs_count];
	vs_y[i] = vs_y[vs_count];
	vs_sprite[i] = vs_sprite[vs_count];
	vs_scale[i] = vs_scale[vs_count];
}
void vsAnim() {
	for (int i = 0; i < vs_count; ) {
		vs_y[i]+=time_step*.25;
		vs_scale[i]-=time_step*3;
		if (vs_scale[i]<=-1.0f) {
			delVsP(i);
			continue;
		}
		i++;
	}
}
#include <own/nmath.h>

int enmMvBez(size_t i, BezPath* bez) {

	mv_t[i] += time_step / bez->t;
	if (mv_t[i]>=1) {
		mv_left[i]--;
		//movement
		if (mv_left[i] == 0) {
			del_enm(i);
			mv_t[i]=0;
			return 1;
		}

		p0x[i] += bez->x[2];
		p0y[i] += bez->y[2];
		mv[i]++;
		mv_t[i] -= 1;
	}
	old_x[i]=x[i];
	old_y[i]=y[i];
	x[i] = p0x[i] + calc_bez(mv_t[i], bez->x);
	y[i] = p0y[i] + calc_bez(mv_t[i], bez->y);

	return 0;
}
int enmMvCirc(size_t i,CircPath* circ) {
	int result=0;

	mv_t[i] += time_step;

	float angle = circ->v * mv_t[i]+(float)ecl_i[i]*circ->off_p_ins*2*N_PI;
	float radius = circ->r - circ->g * mv_t[i];

	if (radius < 0.0f) {
		radius = 0.0f;
		mv_t[i] = 0;
		result=1;
		del_enm(i);
		return 1;
	}

	old_x[i] = x[i];
	old_y[i] = y[i];

	x[i] = circ->c_x + cosf(angle) * radius;
	y[i] = circ->c_y + sinf(angle) * radius;

	return result;
}

void enemyLoop() {
	yy_count=0;

	for (size_t i = 0; i < count; )
	{
		if (Player::collide(x[i], y[i], 0.3f, hp[i])) {
			kill_enm(i);
			continue;
		}
		if (mv[i] != nullptr)
		{
			bool skip = std::visit([&](auto& path) {
				using T = std::decay_t<decltype(path)>;

				if constexpr (std::is_same_v<T, BezPath>)
					return enmMvBez(i, &path);

				else if constexpr (std::is_same_v<T, CircPath>)
					return enmMvCirc(i, &path);

			}, *mv[i]);

			if (skip)
				continue;
		}
		//if (enmMvBez(i))continue;
		//if (enmMvCirc(i))continue;

		if (mv_left[i] == 0) {
			del_enm(i);
			continue;
		}

		const int MAX_FRAME=16;
		if((sprite[i] & 0xFFFF)<13) {
			if ((sprite[i] & 0xFFFF)<9) {
				//8 8 16
				//offY/anim offX/frame sprite
				int s0 = sprite[i] & 0xFFFF;          // 16 bits: sprite
				int s1 = (sprite[i] >> 16) & 0xFF;    // 8 bits: frame
				int s2 = (sprite[i] >> 24) & 0x7F;    // 7 bits: anim
				int s3 = (sprite[i] >> 31) & 0x01;     // 1 bit: mirror
				if(x[i]-old_x[i]<0) {
					if (s3==1) { //looking left
						if (s2==0) { //idle
							s2=1;//start rotate anim
							s1=0;
						}else if (s2==1) {	//rotating
							s1++;
							if (s1>=MAX_FRAME) {
								s2=2; //start moving anim
								s1=0;
							}
						}else { //moving
							s1++;
							s1%=MAX_FRAME;
						}
					}else { //looking right
						if (s2==0) { //idle
							s2=1;//start rotate anim
							s1=0;
							s3=1; //mirror
						}else if (s2==1) {	//rotating
							s1--;
							if (s1<=0) s2=0; //start idle anim
						}else { //moving
							s1=MAX_FRAME-1;
							s2=1;//start rotating anim
						}
					}
				}
				else if (x[i]-old_x[i]>0) {
					if (s3==0) { //looking right
						if (s2==0) { //idle
							s2=1;//start rotate anim
							s1=0;
						}else if (s2==1) {	//rotating
							s1++;
							if (s1>=MAX_FRAME) {
								s2=2; //start moving anim
								s1=0;
							}
						}else { //moving
							s1++;
							s1%=MAX_FRAME;
						}
					}else { //looking left
						if (s2==0) { //idle
							s2=1;//start rotate anim
							s1=0;
							s3=0; //mirror
						}else if (s2==1) {	//rotating
							s1--;
							if (s1<=0) s2=0; //start idle anim
						}else { //moving
							s1=MAX_FRAME-1;
							s2=1;//start rotating anim
						}
					}
				}
				else {
					s3=0;
					s1++;
					s1%=MAX_FRAME;
				}

				sprite[i] =
				(s0 & 0xFFFF) |
				((s1 & 0xFF) << 16) |
				((s2 & 0x7F) << 24) |
				((s3 & 0x01) << 31);

				//sprite[i] = (sprite[i] & 0xFFFF) | ((((sprite[i] >> 16) + 1) & 3) << 16);//index|offset

			}
			else{
				sprite[i] = (sprite[i] & 0xFFFF) | ((((sprite[i] >> 16) + 1) & 31) << 16);//index|offset
				newVsP(x[i],y[i],sprite[i]);
				}
		}else {
			yy_x[yy_count]=x[i];
			yy_y[yy_count]=y[i];
			yy_sprite[yy_count]=sprite[i]+1;
			yy_count++;
		}
		enmSh(i);

		i++;
	}
	if (Boss::getCount()!=0) {
		eid[count]=99;
		x[count]=Boss::getX()[0];
		y[count]=Boss::getY()[0];
		if (Player::collide(x[count], y[count], 0.3f, Boss::getHP()[0])) {
			Boss::killBoss();
		}
	}
	vsAnim();
	Enemy::render();
}
void Enemy::clear() {
	count = 0;
}

void clearAllEntities()
{
	Enemy::clear();
	Bullet::clear();
	Laser::clear();
}