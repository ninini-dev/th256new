#include <own/laser.h>
#include <own/shader.h>
#include <iostream>
#include <vector>
#include <chrono>
#include <glm/glm.hpp>
#include <own/render.h>
#include <own/bullet.h>
#include <own/player.h>
#include <own/enemy.h>
#include <own/glindex.h>
#include <own/drop.h>
#include <own/score.h>
#include <own/ecl.h>

using namespace std;
using namespace glm;

float time_step = 1.0 / 60.0;

#include <boss.h>
bool gameLoop() {
	static auto lastTime = chrono::steady_clock::now();

	auto currentTime = chrono::steady_clock::now();
	if (chrono::duration<double>(currentTime - lastTime).count() >= time_step) {
		//std::cout << "\033[H\033[2J" << std::flush;

		GLFrame();

		ECLLoop();

		glUseProgram(SpriteRender::SHAD);
		glBindVertexArray(SpriteRender::VAO);
		glBindBuffer(GL_ARRAY_BUFFER, SpriteRender::VBO);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		bulletLoop();
		playerLoop();
		enemyLoop();
		dropLoop();
		bossLoop();

		uiLoop();

		glUseProgram(LaserRender::SHAD);
		glBindVertexArray(LaserRender::VAO);
		glBindBuffer(GL_ARRAY_BUFFER, LaserRender::VBO);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, LaserRender::SSBO);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);

		laserLoop();
		hpBarLoop();
		//laserUpdate();

		lastTime = chrono::steady_clock::now();

		return 1;
	}
	return 0;
}
int main() {

	GLFWStart();

	while (IsWindowOpen()) {
		GLFWInput();
		if (gameLoop()) {
			GLFWFrame();
		}
	}
	GLFWShutdown();

	return 0;
}