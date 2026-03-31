#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include<stb/stb_image.h>

#include <iostream>

#include"Texture.h"
#include"shaderClass.h"
#include"VAO.h"
#include"VBO.h"
#include"EBO.h"


GLfloat vertices[] =
{//      COORDS      /      COLORS         //
	 -0.5,-0.5, 0.0,	0.44, 0.45, 0.38,	0.0, 0.0,
	 -0.5, 0.5, 0.0,	0.37, 0.25, 0.38,	0.0, 1.0,
	  0.5, 0.5, 0.0,	0.25, 0.28, 0.38,	1.0, 1.0,
	  0.5,-0.5, 0.0,	0.25, 0.38, 0.26,	1.0, 0.0
};

GLuint indices[] =
{
	0, 2, 1,
	0, 3, 2

};

int main() {



	//Initializes GLFW
	glfwInit();

	//Tells GLFW the version of OpenGL we are using
	//We are using V3.3 in this case
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


	//Creates window
	GLFWwindow* window = glfwCreateWindow(800, 800, "OpenGl-Test", NULL, NULL);

	//Checks if window was created
	if (window == NULL) {
		std::cout << "Failed to create window" << std::endl;
		return -1;
	}
	glfwMakeContextCurrent(window);

	//Load glad configured to OpenGL
	gladLoadGL();


	
	glViewport(0, 0, 800, 800);



	Shader shaderProgram("default.vert", "default.frag");

	VAO VAO1;
	VAO1.Bind();

	VBO VBO1(vertices, sizeof(vertices));
	EBO EBO1(indices, sizeof(indices));

	VAO1.LinkAttrib(VBO1, 0, 3, GL_FLOAT, 8 * sizeof(float), (void*)0);
	VAO1.LinkAttrib(VBO1, 1, 3, GL_FLOAT, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	VAO1.LinkAttrib(VBO1, 2, 2, GL_FLOAT, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	VAO1.Unbind();
	VBO1.Unbind();
	EBO1.Unbind();


	GLuint uniID = glGetUniformLocation(shaderProgram.ID, "scale");

	// Texture
	
	Texture testImg("Test_Image.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
	testImg.texUnit(shaderProgram, "tex0", 0);

	//Main loop
	while (!glfwWindowShouldClose(window)) {

		glClearColor(0.41, 0.54, 0.54, 1.0);
		glClear(GL_COLOR_BUFFER_BIT);
		shaderProgram.Activate();
		glUniform1f(uniID, 0.0f);
		testImg.Bind();
		VAO1.Bind();
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(window);


		glfwPollEvents();


	}

	VAO1.Delete();
	VBO1.Delete();
	EBO1.Delete();
	testImg.Delete();
	shaderProgram.Delete();

	//Smoothly Terminates program.-
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}



