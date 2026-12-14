#include <cstdint>
#include <own/score.h>
#include <own/glindex.h>

namespace Score {
	uint16_t Power = 100, Hp, Bomb, Faith;
	uint64_t AcScore, HiScore;
}

using namespace Score;
void getItem(ScoreType type) {
	switch (type)
	{
	case POWER_UP:
		Power+=100;
		if (Power > 400)Power = 400;
		break;
	case HP_FRAG:
		Hp += 40;
		break;
	case HP_UP:
		Hp += 120;
		break;
	case BOMB_FRAG:
		Bomb += 40;
		break;
	case BOMB_UP:
		Bomb += 120;
		break;
	case FULL:
		Power = 400;
		break;
	case POWER:
		Power++;
		if (Power > 400)Power = 400;
		break;
	case FAITH:
		Faith+=10;
		AcScore += Faith;
		break;
	default:
		break;
	}
	//TEMP TEST
	AcScore += 2654;
}
#include <glm/vec2.hpp>
using namespace glm;
//20,7F
//18

//30-39
//57,56,73,78,54


struct Font
{
	char* g;
};
Font font_a;
void loadFont() {

	font_a.g = new char[15];
	int j = 0;
	for (char i = 0x30; i <= 0x39; )
	{
		font_a.g[j] = i;
		i++;
		j++;
	}
	char temp[] = {
	0x57,0x56,0x73,0x78,0x54
	};
	for (size_t i = 0; i < 5; i++)
	{
		font_a.g[j] = temp[i];
		j++;
	}
}
#include <own/shader.h>
#include <own/texture.h>
GLuint VBO, VAO,TEX,SHAD;
void loadShader() {

	SHAD = CreateShader("ui");
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	//================VBO===================
	const GLfloat quadVertices[] = {
		 0,1,// Arriba-Izquierda
		 0,0,// Abajo-Izquierda
		 1,1,// Arriba-Derecha
		 1,0// Abajo-Derecha
	};
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	const size_t vertexSize = sizeof(quadVertices);
	const size_t instanceSize = 2 * sizeof(GLuint);
	
	glBufferData(
		GL_ARRAY_BUFFER,
		vertexSize + 1024 * sizeof(GLuint) * 2,
		nullptr,
		GL_DYNAMIC_DRAW
	);

	glBufferSubData(
		GL_ARRAY_BUFFER,
		0,
		vertexSize,
		quadVertices
	);

	glVertexAttribPointer(
		0, 2, GL_FLOAT, GL_FALSE,
		2 * sizeof(GLfloat), (void*)0
	);
	glEnableVertexAttribArray(0);

	// Atributo 1: INDEX
	glVertexAttribIPointer(
		1, 1, GL_UNSIGNED_INT,
		instanceSize, (void*)vertexSize
	);
	glEnableVertexAttribArray(1);
	glVertexAttribDivisor(1, 1);

	// Atributo 2: ACUM
	glVertexAttribIPointer(
		2, 1, GL_UNSIGNED_INT,
		instanceSize, (void*)(vertexSize + sizeof(GLuint))
	);
	glEnableVertexAttribArray(2);
	glVertexAttribDivisor(2, 1);

	TEX = CreateTexture("res/sprites/ascii_1280.png");
	glUniform1i(glGetUniformLocation(SHAD, "colorTex0"), 0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
	glBindVertexArray(0);
}
int uiInit() {
	loadFont();
	loadShader();

	return 0;
}
int uiDel() {
	delete[] font_a.g;
	return 0;
}

int getDigit(uint64_t n, int x) {
while (x-- > 0)
n /= 10;

return n % 10;
}
void drawText(vec2 cursor, GLuint* arr, GLsizei size, GLsizei count) {

	glUniform2f(
		glGetUniformLocation(SHAD, "cursor"),
		cursor.x, cursor.y
	);

	glBufferSubData(GL_ARRAY_BUFFER, sizeof(GLuint) * 8, size, arr);

	glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, count);
}
int digitCount(uint64_t n) {
    int count = 0;
    do {
        count++;
        n /= 10;
    } while (n != 0);

    return count;
}
#include <iostream>
void scoreDraw() {
	int digits = digitCount(AcScore);
	GLuint test[30] = {};

	int acum = 0;
	int count = 0;

	for (int i = digits - 1; i >= 0; i--) {

		// Insertar coma despu�s de cada grupo de 3
		if (i != digits - 1 && (i + 1) % 3 == 0) {
			acum += 2;
			test[count++] = 14; // ID coma
			test[count++] = acum;
			acum += 2;
		}

		int digit = getDigit(AcScore, i);

		test[count++] = digit;
		test[count++] = acum;

		acum += 10;
	}
	drawText(vec2(100, 730), test, sizeof(GLuint)*count,count/2);
}
#include <string>
void WIPDRAW() {

	static char scoreFont[]="0123456789./,";
	static char pickUpFont[]="0123456789";

	glUseProgram(SHAD);
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBindTexture(GL_TEXTURE_2D, TEX);

	glUniform2f(
		glGetUniformLocation(SHAD, "screenSize"),
		800, 800
	);

	GLuint arr[30]={};
	std::string s = std::to_string(Score::AcScore);
	for (int i = (int)s.size() - 3; i > 0; i -= 3)
		s.insert(i, ",");
	for (int i=0;i<s.length();i++)
		arr[i]= (GLuint)(strchr(scoreFont, s.at(i))-scoreFont);

	drawText(vec2(100, 730), arr, sizeof(GLuint)*s.length(),s.length()/2);
}
void uiLoop() {
	static int init = uiInit();
	//uiDraw();
	WIPDRAW();
}