#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>
#include <own/glindex.h>
#include <own/texture.h>
#include <GLFW/glfw3.h>
#include <own/render.h>
#include <own/shader.h>
#include <own/player.h>

GLFWwindow* window;

bool IsWindowOpen() { return !glfwWindowShouldClose(window); }
#include <string>
namespace BossRender{
	GLuint TEX_LIFE_BAR, TEX_BOSS;
	void setTexture(int i) {
		TEX_BOSS = CreateTexture( ("res/sprites/boss/enm" + std::to_string(i) + ".png").c_str());
	}
}
namespace LaserRender {
	GLuint VBO, VAO, SHAD, TEX,U_TEXW,U_LEN,U_HEAD, U_COLOR,SSBO,U_OFF;
	GLfloat* PTR;

	void prepareGLProgram() {
		SHAD = CreateShader("laser");

		//================VAO===================
		glGenVertexArrays(1, &VAO);
		glBindVertexArray(VAO);

		//================SSBO===================
		glGenBuffers(1, &SSBO);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, SSBO);
		glBufferData(
			GL_SHADER_STORAGE_BUFFER,
			sizeof(GLuint) * 4 * MAX_LASER * MAX_LASER_LENGTH,
			nullptr,
			GL_DYNAMIC_DRAW
		);
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, SSBO);

		//================VBO===================
		glGenBuffers(1, &VBO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER,MAX_LASER* sizeof(GLuint)*2, NULL, GL_DYNAMIC_DRAW);

		glEnableVertexAttribArray(1);
		glVertexAttribIPointer(
			1,                  // location
			1,                  // cantidad de componentes
			GL_UNSIGNED_INT,    // tipo
			sizeof(GLuint),     // stride
			(void*)0            // offset
		);

		//================TEXTURE===================
		LaserRender::TEX = CreateTexture("res/sprites/laser1.png");
		BossRender::TEX_LIFE_BAR = CreateTexture("res/sprites/lifebar.png");
		glUniform1i(glGetUniformLocation(LaserRender::SHAD, "colorTex0"), 0);
		
		//================UNIFORMS===================

		U_HEAD = glGetUniformLocation(SHAD, "aH");
		U_LEN = glGetUniformLocation(SHAD, "aL");
		U_COLOR = glGetUniformLocation(SHAD, "aC");
		U_TEXW= glGetUniformLocation(SHAD, "texW");
		U_OFF= glGetUniformLocation(SHAD, "off");
		//================UNBIND===================
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
		glBindVertexArray(0);


	}
}

namespace SpriteRender {
	GLuint VBO, VAO, SHAD, TEX_ETAMA, U_SCL, U_SPR, TEX_ENM,TEX_PL,TEX_DROP,TEX_ASCII;
	void prepareGLProgram() {
		SHAD = CreateShader("sprite");

		//================VAO===================
		glGenVertexArrays(1, &VAO);
		glBindVertexArray(VAO);

		//================VBO===================
		const GLfloat quadVertices[] = {
		+	-.5,  .5, 0,1,// Arriba-Izquierda
			-.5, -.5, 0,0,// Abajo-Izquierda
			 .5,  .5, 1,1,// Arriba-Derecha
			 .5, -.5  ,1,0// Abajo-Derecha
		};
		glGenBuffers(1, &VBO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);

		//GLfloat MAX_VERTEX = 100 * 100 * 4;
		glBufferData(GL_ARRAY_BUFFER, (MAX_BULLET*7+16) * sizeof(GLfloat), NULL, GL_DYNAMIC_DRAW);
		glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(quadVertices), quadVertices);

		//================VAO===================
		int off = 0;
		glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), (void*)off);
		glEnableVertexAttribArray(0);
		off += sizeof(quadVertices);
		glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(GLfloat), (void*)off);
		glEnableVertexAttribArray(1);
		glVertexAttribDivisor(1, 1);
		off += MAX_BULLET * sizeof(GLfloat);
		glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(GLfloat), (void*)off);
		glEnableVertexAttribArray(2);
		glVertexAttribDivisor(2, 1);
		off += MAX_BULLET * sizeof(GLfloat);
		glVertexAttribIPointer(3, 1, GL_UNSIGNED_INT, sizeof(GLuint), (void*)off);
		glEnableVertexAttribArray(3);
		glVertexAttribDivisor(3, 1);
		off += MAX_BULLET * sizeof(GLuint);
		glVertexAttribIPointer(4, 1, GL_INT, sizeof(GLint), (void*)off);
		glEnableVertexAttribArray(4);
		glVertexAttribDivisor(4, 1);
		off += MAX_BULLET * sizeof(GLfloat);
		glVertexAttribIPointer(5, 1, GL_INT, sizeof(GLfloat), (void*)off);
		glEnableVertexAttribArray(5);
		glVertexAttribDivisor(5, 1);
		off += MAX_BULLET * sizeof(GLfloat);
		glVertexAttribIPointer(6, 1, GL_INT, sizeof(GLfloat), (void*)off);
		glEnableVertexAttribArray(6);
		glVertexAttribDivisor(6, 1);

		//================UNIFORMS===================

		U_SPR = glGetUniformLocation(SHAD, "uSprite");
		U_SCL = glGetUniformLocation(SHAD, "uScale");

		//================TEXTURE===================
		SpriteRender::TEX_ETAMA = CreateTexture("res/sprites/etama.png");
		SpriteRender::TEX_ENM = CreateTexture("res/sprites/enemy.png");
		SpriteRender::TEX_PL = CreateTexture("res/sprites/player/pl00/pl00.png");
		SpriteRender::TEX_DROP = CreateTexture("res/sprites/item.png");
		SpriteRender::TEX_ASCII = CreateTexture("res/sprites/ascii_1280.png");
		glUniform1i(glGetUniformLocation(SHAD, "colorTex0"), 0);

		//================UNBIND===================
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);


	}
}

void rendInit() {
	//================PREPARE===================
	gladLoadGL();

	glViewport(100, 100, 800, 800);

	SetUpStbiForTextures();

	LaserRender::prepareGLProgram();
	SpriteRender::prepareGLProgram();

	//================FINAL===================
	glEnable(GL_BLEND);



}

void EditorStart() {
	//IMGUI
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;

	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
	io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

	ImGui::StyleColorsDark();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 460");
}

void GLFWStart() {

	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	window = glfwCreateWindow(1000, 1000, "Game", NULL, NULL);
		
	glfwMakeContextCurrent(window);

	rendInit();
	glfwSwapBuffers(window);

	EditorStart();
}
void EditorShutdown() {
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
}
void GLFWShutdown() {
	EditorShutdown();

	glfwDestroyWindow(window);
	glfwTerminate();
}

void EditorFrame() {
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();
}

void GLFrame() {
	// Fondo exterior negro
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	// Área de juego verde (800x800)
	glEnable(GL_SCISSOR_TEST);
	glScissor(100, 100, 800, 800);

	glClearColor(0.07f, 0.17f, 0.13f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	glDisable(GL_SCISSOR_TEST);

	// Viewport del juego
	glViewport(100, 100, 800, 800);

	EditorFrame();
}
#include <editor/editor.h>
//ImGui::Text("Player Position: (%.2f, %.2f)", pl_x, pl_y);

void EditorRend() {
	ImGuiLoop();

	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

	if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
		GLFWwindow* backup = glfwGetCurrentContext();

		ImGui::UpdatePlatformWindows();
		ImGui::RenderPlatformWindowsDefault();

		glfwMakeContextCurrent(backup);
	}
}

void GLFWFrame() {
	EditorRend();

	glfwSwapBuffers(window);
	glfwPollEvents();
}

#include <own/input.h>
void GLFWInput() {
	Input::update(window);
}
namespace RenderFunc {
	void SetData(GLintptr off, const void* value, size_t count,
		   GLenum format, GLenum type, bool clearMode) {
		off*=sizeof(GLfloat);
		GLsizeiptr size = count * (type == GL_FLOAT || type == GL_INT || type == GL_UNSIGNED_INT
			? sizeof(GLuint) : 0);

		if (!clearMode)
			glBufferSubData(GL_ARRAY_BUFFER, off, size, value);
		else
			glClearBufferSubData(GL_ARRAY_BUFFER, format, off, size,
								 format == GL_R32F ? GL_RED : GL_RED_INTEGER,
								 type, value);
	}
	void SetX(float* v, size_t c, bool clear) {
		SetData(16 + 0 * MAX_BULLET, v, c, GL_R32F, GL_FLOAT, clear);
	}

	void SetY(float* v, size_t c, bool clear) {
		SetData(16 + 1 * MAX_BULLET, v, c, GL_R32F, GL_FLOAT, clear);
	}

	void SetDir(float* v, size_t c, bool clear) {
		SetData(16 + 2 * MAX_BULLET, v, c, GL_R32F, GL_FLOAT, clear);
	}
	void SetSprite(GLint* v, size_t c, bool clear) {
		SetData(16 + 3 * MAX_BULLET, v, c, GL_R32I, GL_INT, clear);
	}
	void SetAlpha(float* v, size_t c, bool clear) {
		SetData(16 + 4 * MAX_BULLET, v, c, GL_R32F, GL_FLOAT, clear);
	}
	void SetScale(float* v, size_t c, bool clear) {
		SetData(16 + 5 * MAX_BULLET, v, c, GL_R32F, GL_FLOAT, clear);
	}
	void Draw(size_t count) {
		glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, count);
	}
}