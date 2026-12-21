#pragma once
#include <cstdint>

#include "glad.h"

enum BulletColor {
	BLACK, D_RED,RED,D_MAGENTA,MAGENTA,D_BLUE,BLUE,D_CYAN,CYAN,D_GREEN,GREEN,LIME,D_YELLOW,YELLOW,ORANGE,WHITE
};

struct BulletData {
	float speed;
	uint8_t color, type;
	bool isLaser;
	float rate;
};
void bulletLoop();
void new_etama(float x, float y,float dir, BulletData data);
namespace Bullet { void clear(); } 