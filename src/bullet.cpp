#include <numbers>
#include <own/bullet.h>
#include <own/glindex.h>
#include <GLFW/glfw3.h>
#include <own/nmath.h>
namespace Bullet {
	float x[MAX_BULLET] = {};
	float y[MAX_BULLET] = {};
	float speed[MAX_BULLET] = {};
	//GLuint dir[MAX_BULLET] = {};
	float f_dir[MAX_BULLET] = {};
	float rate[MAX_BULLET] = {};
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
		0.0625	,0.0625,
		0.0625	,0.0625,
		0.0625	,0.0625,
		0.0625	,0.0625,
		0.0625	,0.0625,
		0.0625	,0.0625,
		0.0625	,0.0625,
		0.0625	,0.0625,
		0.0625	,0.0625,
		0.0625	,0.0625,
		0.0625	,0.0625,
		0.0625	,0.0625,
		0.0625	,0.0625,
		0.0625	,0.0625,
	};

	void render() {
		glUniform4fv(SpriteRender::U_SPR, 32, u_sprite);
		glUniform2fv(SpriteRender::U_SCL, 32, u_scale);
		glBindTexture(GL_TEXTURE_2D, SpriteRender::TEX_ETAMA);
		RenderFunc::SetX(x,count);
		RenderFunc::SetY(y,count);
		RenderFunc::SetDir(f_dir,count);
		RenderFunc::SetSprite(sprite,count);
		float fzero=0;
		RenderFunc::SetAlpha(&fzero,count,true);
		RenderFunc::Draw(count);
	}

	void clear() {
		count = 0;
	}
}
#include <iostream>
using namespace Bullet;

void new_etama(float px, float py,float pdir,BulletData data) {
	if (count >= MAX_BULLET) return;
	x[count] = px;
	y[count] = py;
	f_dir[count]=pdir;
	//dir[count] = pdir;
	rate[count]=data.rate;
	speed[count] = data.speed;
	//sprite[i] = (sprite[i] & 0xFFFF) | ((((sprite[i] >> 16) + 1) & 3) << 16);//index|offset
	sprite[count] = (data.type & 0xFFFF) | (data.color*4 << 16);
	count++;
}
void del_etama(uint16_t i) {
	count--;
	x[i] = x[count];
	y[i] = y[count];
	f_dir[i]=f_dir[count];
	//dir[i] = dir[count];
	speed[i] = speed[count];
	sprite[i] = sprite[count];
	rate[i]=rate[count];
}
void bulletLoop() {
	for (size_t i = 0; i < count; )
	{
		//y[i] +=n_cos(dir[i])*speed[i]*time_step;
		//x[i] += n_sin(dir[i]) * speed[i] * time_step;
		//dir[i]+=rate[i];
		//dir[i]%=256;
		y[i] +=std::cos(f_dir[i])*speed[i]*time_step;
		x[i] +=std::sin(f_dir[i])*speed[i]*time_step;
		f_dir[i]+=rate[i]*time_step;

		if (x[i] > 1 || y[i] > 1 || x[i] < -1 || y[i] < -1) {
			del_etama(i);
			continue;
		}
		i++;
	}

	Bullet::render();
}

