#include <cstdint>
#include <own/nmath.h>
#include <own/glindex.h>
#include <own/laser.h>
#include <glm/vec2.hpp>
#include <own/random.h>
#include <own/player.h>
using namespace glm;
namespace Laser {
	float x[MAX_LASER];
	float y[MAX_LASER];
	float hx[MAX_LASER * MAX_LASER_LENGTH];
	float hy[MAX_LASER * MAX_LASER_LENGTH];
	float speed[MAX_LASER];
	uint8_t dir[MAX_LASER];
	uint16_t count;
	vec2 n_v[MAX_LASER*MAX_LASER_LENGTH*2];
	GLsizei first[MAX_LASER];
	GLsizei counts[MAX_LASER];
	GLsizei head[MAX_LASER];
	GLsizei length[MAX_LASER];
	GLuint color[MAX_LASER];
	int visibility[MAX_LASER];
	
	void clear() {
		count = 0;
	}
}
using namespace Laser;
using namespace LaserRender;

void new_laser(float in_x, float in_y,BulletData data) {
	if (count >= MAX_LASER) return; //si el limite es 51, falla
	x[count] = in_x;
	y[count] = in_y;
	dir[count] = 0;
	head[count] = 0;
	length[count] = 0;
	first[count] = count * 200;
	visibility[count] = 0;
	color[count] = data.color;
	speed[count] = data.speed;
	count++;
}
#include <algorithm>
void del_laser(int i) {
	count--;
	x[i] = x[count];
	y[i] = y[count];
	dir[i] = dir[count];
	head[i] = head[count];
	length[i] = length[count];
	visibility[i] = visibility[count];
	color[i] = color[count];
	speed[i] = speed[count];
	std::copy(
		hx + count * MAX_LASER_LENGTH,
		hx + (count+1) * MAX_LASER_LENGTH,
		hx + i * MAX_LASER_LENGTH
	);
	std::copy(
		hy + count * MAX_LASER_LENGTH,
		hy + (count + 1) * MAX_LASER_LENGTH,
		hy + i * MAX_LASER_LENGTH
	);
	std::copy(
		n_v + count * MAX_LASER_LENGTH * 2,
		n_v + (count + 1) * MAX_LASER_LENGTH * 2,
		n_v + i * MAX_LASER_LENGTH * 2
	);
}
#include <iostream>
void laserLoop() {
	
	//new_laser();

	static int a = 0;
	static float w = 0.03;
		
	glBindTexture(GL_TEXTURE_2D, LaserRender::TEX);


	for (size_t i = 0; i < count; )
	{
		float icos = n_cos(dir[i]), isin = n_sin(dir[i]);
		x[i] += icos * time_step;
		y[i] += isin * time_step;

		bool isInvisible = x[i] > 1 || y[i] > 1 || x[i] < -1 || y[i] < -1;
		visibility[i] += !isInvisible;

		length[i]++;
		if (length[i] > 100) {
			length[i] = 100;
			visibility[i] -= isInvisible;
		}

		if (visibility[i] <= 0) {
			del_laser(i);
			continue;
		}

		do {
			size_t j = (head[i] + a) * 2;
			n_v[j] = { x[i] + isin * w, y[i] - icos * w };
			n_v[j + 1] = { x[i] - isin * w, y[i] + icos * w };

			head[i]++;
			head[i] %= 100;
		} while (head[i] == 0); //si es el extremo, copia el valor al incio
		
		hx[i * 100 + head[i]] = x[i];
		hy[i * 100 + head[i]] = y[i];//capas deba ir dentro del do while

		
		for (size_t j = 0; j < length[i]; j++)
		{
			float dx = pl_x - hx[j + 100 * i];
			float dy = pl_y - hy[j + 100 * i];
			float d2 = dx * dx + dy * dy;
		}

		dir[i]++;
		counts[i] = length[i] * 2;

		a += 100;
		i++;
	}
	a = 0;

	const GLfloat texw=0.0625;
	glUniform1f(U_TEXW, texw);
	glUniform1uiv(U_HEAD, count, (const GLuint*)head);
	glUniform1uiv(U_LEN, count, (const GLuint*)length);
	glUniform1uiv(U_COLOR, count, (const GLuint*)color);
	const GLfloat v2off[]={0,0};
	glUniform2fv(U_OFF, 1, v2off);

	glBindBuffer(GL_SHADER_STORAGE_BUFFER, SSBO);
	glBufferSubData(
		GL_SHADER_STORAGE_BUFFER,
		0,              // offset en bytes
		sizeof(vec2) * count * MAX_LASER_LENGTH*2,  // cantidad de bytes
		n_v           // datos
	);

	glMultiDrawArrays(
		GL_TRIANGLE_STRIP,
		&first[0],
		&counts[0],
		count
	);

}