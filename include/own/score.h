#pragma once
#include <cstdint>
enum ScoreType {
	POWER_UP, HP_FRAG, HP_UP, BOMB_FRAG, BOMB_UP, FULL, POWER, FAITH
};
namespace Score {
	extern uint16_t Power, Hp, Bomb, Faith;
	extern uint64_t AcScore, HiScore;
}
void uiLoop();
void getItem(ScoreType type);
void newScoreText(float px, float py, size_t value);