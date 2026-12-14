#include <own/random.h>
#include <random>
static std::mt19937 gen(std::random_device{}());

float getRandomRange(float min, float max) {
	std::uniform_real_distribution<float> dist(min, max);
	return dist(gen);
}
void getRandomDirection(float& dirX, float& dirY) {
	std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * 3.14159265f);
	float angle = angleDist(gen);

	dirX = std::cos(angle);
	dirY = std::sin(angle);
 }
size_t getRandomSize(size_t max) {
	std::uniform_int_distribution<size_t> dist(0, max-1);
	return dist(gen);
}