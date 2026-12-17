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

namespace LaserRender {
	GLuint VBO, VAO, SHAD, TEX,U_LEN,U_HEAD, U_COLOR,SSBO;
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
		glUniform1i(glGetUniformLocation(LaserRender::SHAD, "colorTex0"), 0);
		
		//================UNIFORMS===================

		U_HEAD = glGetUniformLocation(SHAD, "aH");
		U_LEN = glGetUniformLocation(SHAD, "aL");
		U_COLOR = glGetUniformLocation(SHAD, "aC");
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
		glBufferData(GL_ARRAY_BUFFER, (MAX_BULLET*6+16) * sizeof(GLfloat), NULL, GL_DYNAMIC_DRAW);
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

	glViewport(0, 0, 800, 800);

	SetUpStbiForTextures();

	LaserRender::prepareGLProgram();
	SpriteRender::prepareGLProgram();

	//================FINAL===================
	

	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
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

	window = glfwCreateWindow(800, 800, "Game", NULL, NULL);
		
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

	glClearColor(.07f, .17f, .13f, 1);
	glClear(GL_COLOR_BUFFER_BIT);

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