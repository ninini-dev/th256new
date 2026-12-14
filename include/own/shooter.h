#pragma once
#include <own/bullet.h>
#include <own/laser.h>
struct ShooterData {
	BulletData bullet;
	uint8_t rate;
	uint16_t delay;
	uint16_t amount, spreadBullet, bursts, spreadBurst;
};

extern ShooterData sh_registry[256][4];