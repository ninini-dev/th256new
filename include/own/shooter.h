#pragma once
#include <own/bullet.h>
#include <own/laser.h>
struct ShooterData {
	BulletData bullet;
	float rate;
	uint16_t delay;
	uint16_t amount, spreadBullet, bursts, spreadBurst;
	bool aimed;
};

extern ShooterData sh_registry[256][4];