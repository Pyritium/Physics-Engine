#include "Shader.h"
std::string GetFileContents(const char* filename)
{
	std::ifstream in(filename, std::ios::binary);
	if (in)
	{
		std::string contents;
		in.seekg(0, std::ios::end);
		contents.resize(in.tellg());
		in.seekg(0, std::ios::beg);
		in.read(&contents[0], contents.size());
		in.close();
		return(contents);
	}
	throw(errno);
};

Shader::Shader(const char* VertexFile, const char* FragFile)
{
	
	std::string VertexCode = GetFileContents(VertexFile);
	std::string FragCode = GetFileContents(FragFile);

	const char* VertexSource = VertexCode.c_str();
	const char* FragmentSource = FragCode.c_str();
	//Create Vertex Shader Object
	GLuint VertexShader = glCreateShader(GL_VERTEX_SHADER);
	//Attach the vertex shader to the vertex shading object
	glShaderSource(VertexShader, 1, &VertexSource, NULL);
	//Compile the vertex shader into machine code
	glCompileShader(VertexShader);

	//Create Fragment Shader Object
	GLuint FragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	//Attach the fragment shader to the fragment shading object
	glShaderSource(FragmentShader, 1, &FragmentSource, NULL);
	//Compile the fragment shader to machine code
	glCompileShader(FragmentShader);

	//Create shader program object
	ID = glCreateProgram();
	//Attach the vertex/fragment shaders into the main shader program
	glAttachShader(ID, VertexShader);
	glAttachShader(ID, FragmentShader);

	//Link all the shaders together and compile into shading program
	glLinkProgram(ID);

	//Clear initialized data to keep tidy
	glDeleteShader(VertexShader);
	glDeleteShader(FragmentShader);
};

/*
* // Reference containers for vertex array obj & vertex buffer obj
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
*/

void Shader::Activate()
{
	glUseProgram(ID);
};

void Shader::Release()
{
	glDeleteProgram(ID);
};
