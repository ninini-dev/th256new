#pragma once
#define ENM_COL_TILES 48
#define MAX_COL_PER_CELL 32
#include <vector>
#include <random>

struct EnemyData {
	size_t hp;
	size_t sprite;
	size_t drop;
};

struct MovePath{
	float x[3], y[3], t;
};

namespace Enemy {
	extern int col_map[ENM_COL_TILES * ENM_COL_TILES][MAX_COL_PER_CELL];
	extern int col_map_size[ENM_COL_TILES * ENM_COL_TILES];

	extern bool isAlive(uint8_t i, uint8_t eid);
	extern void findNearest(float x, float y, uint8_t& bh_tar, uint8_t& bh_eid);
	extern void getPos(float& rx, float& ry, int i);

	void clear();
} 
void new_enemy(float px, float py, EnemyData data,std::vector<MovePath>& mv_input);
void enemyLoop();
