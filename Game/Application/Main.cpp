#include <iostream>
#include <fstream>
#include <cstdlib>
#include <stb/stb_image.h>
//#include "..\Engine\CSpace.h" // Includes OpenGL deriatives
//CSpace Camera(0.0f, 0.0f, 0.0f);




#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Graphics/Graphics.h"
#include "Instance.h"

/* Graphics Render;
	Render.init();

	GLfloat vertices[] =
	{
		-.5f,-.5f,0.0f, //Bottom left corner
		-.5f,.5f,0.0f, //Top left corner
		.5f,.5f,0.0f, //Top right corner
		.5,-.5,0.0f //Bottom right corner
	};

	//Load GLAD to edit OpenGL
	gladLoadGL();
	glViewport(0, 0, 800, 800);

	//Create Vertex Shader Object
	GLuint VertexShader = glCreateShader(GL_VERTEX_SHADER);
	//Attach the vertex shader to the vertex shading object
	glShaderSource(VertexShader, 1, &VertexShaderSource, NULL);
	//Compile the vertex shader into machine code
	glCompileShader(VertexShader);

	//Create Fragment Shader Object
	GLuint FragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	//Attach the fragment shader to the fragment shading object
	glShaderSource(FragmentShader, 1, &FragmentShaderSource, NULL);
	//Compile the fragment shader to machine code
	glCompileShader(FragmentShader);

	//Create shader program object
	GLuint ShaderProgram = glCreateProgram();
	//Attach the vertex/fragment shaders into the main shader program
	glAttachShader(ShaderProgram, VertexShader);
	glAttachShader(ShaderProgram, FragmentShader);

	//Link all the shaders together and compile into shading program
	glLinkProgram(ShaderProgram);

	//Clear initialized data to keep tidy
	glDeleteShader(VertexShader);
	glDeleteShader(FragmentShader);

	GLuint VAO, VBO;

	//Generate VAO/VBO with one object assigned to each
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	//Make VAO current
	glBindVertexArray(VAO);

	//Bind the VBO current and specify its type (Array buffer)
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	//Introduce vertices into the VBO
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	//Confgiure the vertex attribute so OpenGL is familiar with the VBO format
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	//Enable the vertex attribute so that OpenGL knows what item to use
	glEnableVertexAttribArray(0);

	//Bind the VBO and VAO to 0 so no accidental modifications
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	while (!Render.ShouldClose())
	{
		glfwSwapBuffers(Render.window);
		glfwPollEvents();

		glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		glUseProgram(ShaderProgram);
		glBindVertexArray(VAO);
		glDrawArrays(GL_LINE_LOOP, 0, 4);
	}

	Render.release();
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteProgram(ShaderProgram);
	*/
/*
Graphics Render;
	Render.init();

	GLfloat vertices[] =
	{
		-.5f,-.5f,0.0f, //Bottom left corner
		-.5f,.5f,0.0f, //Top left corner
		.5f,.5f,0.0f, //Top right corner
		.5,-.5,0.0f //Bottom right corner
	};

	GLuint indices[] =
	{
		0,3,
		2,1,

	};


	//Load GLAD to edit OpenGL
	gladLoadGL();
	glViewport(0, 0, 800, 800);

	//Create Vertex Shader Object
	GLuint VertexShader = glCreateShader(GL_VERTEX_SHADER);
	//Attach the vertex shader to the vertex shading object
	glShaderSource(VertexShader, 1, &VertexShaderSource, NULL);
	//Compile the vertex shader into machine code
	glCompileShader(VertexShader);

	//Create Fragment Shader Object
	GLuint FragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	//Attach the fragment shader to the fragment shading object
	glShaderSource(FragmentShader, 1, &FragmentShaderSource, NULL);
	//Compile the fragment shader to machine code
	glCompileShader(FragmentShader);

	//Create shader program object
	GLuint ShaderProgram = glCreateProgram();
	//Attach the vertex/fragment shaders into the main shader program
	glAttachShader(ShaderProgram, VertexShader);
	glAttachShader(ShaderProgram, FragmentShader);

	//Link all the shaders together and compile into shading program
	glLinkProgram(ShaderProgram);

	//Clear initialized data to keep tidy
	glDeleteShader(VertexShader);
	glDeleteShader(FragmentShader);

	// Reference containers for vertex array obj & vertex buffer obj
	GLuint VAO, VBO, EBO;

	//Generate VAO/VBO with one object assigned to each
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	//Make VAO current
	glBindVertexArray(VAO);

	//Bind the VBO current and specify its type (Array buffer)
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	//Introduce vertices into the VBO
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	//Configure the vertex attribute so OpenGL is familiar with the VBO format
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	//Enable the vertex attribute so that OpenGL knows what item to use
	glEnableVertexAttribArray(0);

	//Bind the VBO and VAO to 0 so no accidental modifications
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

	while (!Render.ShouldClose())
	{
		glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		glUseProgram(ShaderProgram);
		glBindVertexArray(VAO);
		glDrawElements(GL_POLYGON, 4, GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(Render.window);
		glfwPollEvents();
	};

	Render.release();
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
	glDeleteProgram(ShaderProgram);


*/

double PreviousTime = 0.0f;

const unsigned int Width = 800;
const unsigned int Height = 800;

#include <array>
/*GLfloat vertices[] =
{ //     COORDINATES     /        COLORS          /    TEXTURES   /        NORMALS       //
	-0.5f, 0.0f,  0.5f,     0.83f, 0.70f, 0.44f, 	 0.0f, 0.0f,      0.0f, -1.0f, 0.0f, // Bottom side
	-0.5f, 0.0f, -0.5f,     0.83f, 0.70f, 0.44f,	 0.0f, 5.0f,      0.0f, -1.0f, 0.0f, // Bottom side
	 0.5f, 0.0f, -0.5f,     0.83f, 0.70f, 0.44f,	 5.0f, 5.0f,      0.0f, -1.0f, 0.0f, // Bottom side
	 0.5f, 0.0f,  0.5f,     0.83f, 0.70f, 0.44f,	 5.0f, 0.0f,      0.0f, -1.0f, 0.0f, // Bottom side

	-0.5f, 0.0f,  0.5f,     0.83f, 0.70f, 0.44f, 	 0.0f, 0.0f,     -0.8f, 0.5f,  0.0f, // Left Side
	-0.5f, 0.0f, -0.5f,     0.83f, 0.70f, 0.44f,	 5.0f, 0.0f,     -0.8f, 0.5f,  0.0f, // Left Side
	 0.0f, 0.8f,  0.0f,     0.92f, 0.86f, 0.76f,	 2.5f, 5.0f,     -0.8f, 0.5f,  0.0f, // Left Side

	-0.5f, 0.0f, -0.5f,     0.83f, 0.70f, 0.44f,	 5.0f, 0.0f,      0.0f, 0.5f, -0.8f, // Non-facing side
	 0.5f, 0.0f, -0.5f,     0.83f, 0.70f, 0.44f,	 0.0f, 0.0f,      0.0f, 0.5f, -0.8f, // Non-facing side
	 0.0f, 0.8f,  0.0f,     0.92f, 0.86f, 0.76f,	 2.5f, 5.0f,      0.0f, 0.5f, -0.8f, // Non-facing side

	 0.5f, 0.0f, -0.5f,     0.83f, 0.70f, 0.44f,	 0.0f, 0.0f,      0.8f, 0.5f,  0.0f, // Right side
	 0.5f, 0.0f,  0.5f,     0.83f, 0.70f, 0.44f,	 5.0f, 0.0f,      0.8f, 0.5f,  0.0f, // Right side
	 0.0f, 0.8f,  0.0f,     0.92f, 0.86f, 0.76f,	 2.5f, 5.0f,      0.8f, 0.5f,  0.0f, // Right side

	 0.5f, 0.0f,  0.5f,     0.83f, 0.70f, 0.44f,	 5.0f, 0.0f,      0.0f, 0.5f,  0.8f, // Facing side
	-0.5f, 0.0f,  0.5f,     0.83f, 0.70f, 0.44f, 	 0.0f, 0.0f,      0.0f, 0.5f,  0.8f, // Facing side
	 0.0f, 0.8f,  0.0f,     0.92f, 0.86f, 0.76f,	 2.5f, 5.0f,      0.0f, 0.5f,  0.8f  // Facing side
};

// Indices for vertices order
GLuint indices[] =
{
	0, 1, 2, // Bottom side
	0, 2, 3, // Bottom side
	4, 6, 5, // Left side
	7, 9, 8, // Non-facing side
	10, 12, 11, // Right side
	13, 15, 14 // Facing side
};


GLfloat LightVertices[] =
{ //     COORDINATES     //
	-0.1f, -0.1f,  0.1f,
	-0.1f, -0.1f, -0.1f,
	 0.1f, -0.1f, -0.1f,
	 0.1f, -0.1f,  0.1f,
	-0.1f,  0.1f,  0.1f,
	-0.1f,  0.1f, -0.1f,
	 0.1f,  0.1f, -0.1f,
	 0.1f,  0.1f,  0.1f
};

GLuint LightIndices[] =
{
	0, 1, 2,
	0, 2, 3,
	0, 4, 7,
	0, 7, 3,
	3, 7, 6,
	3, 6, 2,
	2, 6, 5,
	2, 5, 1,
	1, 5, 4,
	1, 4, 0,
	4, 5, 6,
	4, 6, 7
};
*/

glm::vec3 OscillateAroundPoint(glm::vec3 Pos, double Radius, double Frequency, double Time)
{
	// Calculate the current position based on time and frequency
	double angle = Frequency * Time;

	// Calculate the current position on the circle
	double PosX = Pos.x + Radius * std::cos(angle);
	double PosY = Pos.y + Radius * std::cos(angle);;
	double PosZ = Pos.z + Radius * std::sin(angle);

	// Output the current position
	//std::cout << "Current position: (" << PosX << ", " << PosY << ", " << PosZ << ")" << std::endl;

	return glm::vec3(PosX, PosY, PosZ);
};


int main()
{
	Graphics Render;
	Render.init(Width, Height);
	//Load GLAD to edit OpenGL
	

	// Initialize for main (Executable)
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); 
	glfwMakeContextCurrent(Render.window);
	gladLoadGL();

	// Enable the depth
	glEnable(GL_DEPTH_TEST);

	// Enable normal transformation
	glEnable(GL_NORMALIZE);

	//Additive blending lighting
	glEnable(GL_BLEND);

	glBlendFunc(GL_ONE, GL_ZERO);


	glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//GLFWwindow* CurrentContext = glfwGetCurrentContext();
	//std::cout << "(" << Render.window << ") " << CurrentContext << " for Main" << std::endl;

	glViewport(0, 0, Width, Height);

	Camera Cam(Width, Height, glm::vec3(0.0f, 0.0f, 5.0f));
	
	//Object Point(Shape::Cube, glm::vec3(-1.08433, -9.73903, 0.634214), glm::vec3(0.1f,0.1f,0.1f), glm::vec3(0.0f, 0.0f, 0.5f), Cam);
	//Point.Static = 1;

	Object Pyramid(Shape::Cube, glm::vec3(0.0f,0.0f,0.0f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f), Cam);
	Pyramid.Rotation = glm::vec3(30.0f, 30.0f, 0.0f);
	Pyramid.Static = 0;
	//Pyramid.Velocity = glm::vec3(3.0f, 0.0f, 0.0f);
	//Pyramid.Static = 1;
	
	//Object t(Shape::Cube, glm::vec3(0.00673629, -10.0327, 0), glm::vec3(.1f, .1f, .1f), glm::vec3(0.0f, 1.0f, 0.0f), Cam);
	//t.Static = 1;

	
	//Pyramid.Static = 1;
	Object Floor(Shape::Cube, glm::vec3(0.0f, -10.0f, 0.0f), glm::vec3(10.0f, 2.0f, 10.0f), glm::vec3(0.65f, 0.0f, 0.0f), Cam);
	//Pyramid.Velocity = glm::vec3(10, 10, 0);
	Floor.Static = 1;
	//Object Pyramid1(Shape::Cube, glm::vec3(0.0f, -1.0f, -3.0f), glm::vec3(0.35f, 0.35f, 0.35f), glm::vec3(1.0f, 1.0f, 1.0f), Cam);
	//Object Cube(Shape::Pyramid, glm::vec3(0.0f, 1.1f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec3(0.0f, 0.65f, 0.0f), Cam);

	/*Texture Tex("Textures\\Doge.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE);
	Tex.TexUnit(*Cube.ShaderProgram, "tex0", 0);
	Cube.ObjectTexture = &Tex;*/

	Light Lighting(Cam, glm::vec3(0.0f, -3.0f, 0.0f), glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
	Lighting.Brightness = .05f;
	
	/*Shader LightShader("Engine\\Graphics\\Shaders\\Light.vert", "Engine\\Graphics\\Shaders\\Light.frag");

	VAO LightVAO;
	LightVAO.Bind();

	VBO LightVBO(LightVertices, sizeof(LightVertices));
	EBO LightEBO(LightIndices, sizeof(LightIndices));

	LightVAO.LinkAttrib(LightVBO, 0, 3, GL_FLOAT, 3 * sizeof(float), (void*)0);

	LightVAO.Unbind();
	LightVBO.Unbind();
	LightEBO.Unbind();

	// Instantiate values of position of everything, including lights
	glm::vec4 LightColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);

	glm::vec3 LightPos = glm::vec3(0.5f, 1.0f, 0.5f);
	glm::mat4 LightModel = glm::mat4(1.0f);
	LightModel = glm::translate(LightModel, LightPos);
	
	glm::vec3 PyramidPos = glm::vec3(0.0f, 0.0f, 0.0f);
	glm::mat4 PyramidModel = glm::mat4(1.0f);
	PyramidModel = glm::translate(PyramidModel, PyramidPos);

	LightShader.Activate();
	// Set all matrices in light frag & vert files
	glUniformMatrix4fv(glGetUniformLocation(LightShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(LightModel));
	glUniform4f(glGetUniformLocation(LightShader.ID, "LightColor"), LightColor.x, LightColor.y, LightColor.z, LightColor.w);
	ShaderProgram.Activate();
	// Set all matrices in vert & frag files
	glUniformMatrix4fv(glGetUniformLocation(ShaderProgram.ID, "model"), 1, GL_FALSE, glm::value_ptr(PyramidModel));
	glUniform4f(glGetUniformLocation(ShaderProgram.ID, "LightColor"), LightColor.x, LightColor.y, LightColor.z, LightColor.w);
	glUniform3f(glGetUniformLocation(ShaderProgram.ID, "LightPos"), LightPos.x, LightPos.y, LightPos.z);*/
	// Textures
	 
	//Texture Doge("Textures\\Doge.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE);
	//Doge.TexUnit(ShaderProgram, "tex0", 0);

	float Rot = 0.005f;
	int Steps = 0;

	//std::vector<HalfEdge*> Edges = Pyramid.ReturnEdges();
	
	while (!Render.ShouldClose())
	{
		double CurrentTime = glfwGetTime();
		double DeltaTime = CurrentTime - PreviousTime;
		PreviousTime = CurrentTime;

		glClearColor(0.0f, 0.0f, 1.0f, 1.0f);

		// Clear back buffer & depth buffer so we can render each frame
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		Cam.Inputs(Render.window);
		// Register inputs
		// Update the matrix with the proper input variables
		
		std::vector<Object*> Objects = ReturnObjects();
		for (Object* Obj : Objects)
		{
			Obj->Draw();
			Obj->Update(DeltaTime);
		}
		

		//Pyramid.Position -= glm::vec3(0.0f, 0.01f, 0.0f);
		//glm::vec3 Pos = OscillateAroundPoint(Pyramid.Position, 2.0, .5, DT);

		//Cube.Rotation -= glm::vec3(0.5f, 0.0f, 0.0f);

		//Cube.Position -= glm::vec3(0.0f, 0.005f, 0.0f);

 		//Lighting.Position = Pyramid1.Position;
		//Pyramid.Rotation += glm::vec3(-.1,0,.1);
		//Pyramid1.Position = Lighting.Position;
		//Cube.Move(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, glm::radians(Rot)));
		//Pyramid.Move(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, glm::radians(Rot), 0.0f));
		//Pyramid1.Move(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(glm::radians(Rot), 0.0f, 0.0f));
		
		// Set the camera position in the frag file
		//glUniform3f(glGetUniformLocation(ShaderProgram.ID, "CamPos"), Cam.Position.x, Cam.Position.y, Cam.Position.z);
		//
		
		//Doge.Bind();
		
		
		/*LightShader.Activate();
		// Send the camera matrix to the vertex shader
		Cam.Matrix(LightShader, "CamMatrix");
		LightVAO.Bind();
		glDrawElements(GL_TRIANGLES, sizeof(LightIndices) / sizeof(int), GL_UNSIGNED_INT, 0);
		*/

		
		
		glfwSwapBuffers(Render.window);

		glfwPollEvents();
	};

	Render.release();
	std::vector<Object*> Objects = ReturnObjects();
	for (Object* Obj : Objects)
	{
		Obj->Destroy();
	}
	
	//Doge.Release();
	/*LightVAO.Release();
	LightVBO.Release();
	LightEBO.Release();
	LightShader.Release();*/

   return 0;
}