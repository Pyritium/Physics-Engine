#ifndef INSTANCES
#define INSTANCES


// Physics engine & other definitions for opengl, like glm etc
#include "Physics/General.h"

#include "Enum.h"
#include "Graphics/Graphics.h"
#include "Camera.h"
#include "Graphics/Shaders/EBO.h"
#include "Graphics/Shaders/VBO.h"
#include "Graphics/Shaders/VAO.h"

#include <map>


/*struct PresetVertices
{
	std::unordered_map<std::string, std::vector<GLfloat>> Cube;
	
	std::vector<GLfloat> Vertices = {};

	Cube[std::string("Vertices")] = Vertices;

	const GLuint Cube[] =
	{
		Vertices[] = {};
	Indices[] = {};
	};
};*/ 


#ifdef ENGINE_DLL_EXPORTS
#define ENGINE_DLL_API __declspec(dllexport)
#else
#define ENGINE_DLL_API __declspec(dllimport)
#endif


class ENGINE_DLL_API Object;


extern "C" {
	ENGINE_DLL_API std::vector<Object*>& ReturnObjects();
}

class ENGINE_DLL_API Object
{
public:
	bool Static = 0; // As in, suspended and physics do not apply to it

	glm::vec3 Position = glm::vec3(0, 0, 0);
	glm::vec3 Rotation = glm::vec3(0.0f, 0.0f, 0.1f);

	glm::vec3 Velocity = glm::vec3(0, 0, 0);
	glm::vec3 AngularVelocity = glm::vec3(0, 0, 0);
	
	glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);

	glm::vec3 Size;
	glm::vec3 Color;

	float Transparency;
	float Shininess = 256.0f;
	float Mass;

	Material Material = Material::Polymer;
	Shape ObjectShape = Shape::Cube;
	
	Texture* ObjectTexture = nullptr;

	Object(Shape shape, glm::vec3 pos, glm::vec3 size, glm::vec3 color, Camera& cam);

	void Destroy();
	void Transform(glm::vec3 pos, glm::vec3 rot);
	void Draw();
	void Update(float DeltaTime);
	std::tuple<GLfloat*, GLfloat, GLuint, GLuint> ReturnObjectData();
	std::vector<GLfloat> ReturnTransformedVertices();
	std::unique_ptr<Shader> ShaderProgram;

	std::vector<HalfEdge*> ReturnEdges()
	{
		return Edges;
	}

	Camera*& GetCamera()
	{
		return Cam;
	}

	Simplex simplex;

private:
	glm::vec3 CalculateCenterOfMass();
	glm::mat3 GetInertiaTensor();
	

	Camera* Cam;

	std::unique_ptr<VAO> vao;
	std::unique_ptr<VBO> vbo;
	std::unique_ptr<EBO> ebo;

	std::vector<HalfEdge*> Edges;
	std::vector<Face*> Faces;

	GLfloat* Vertices = nullptr;
	GLuint* Indices = nullptr;

	GLfloat VerticesSize;
	GLuint IndicesSize;


	float SurfaceArea = 0.0f;
};

class ENGINE_DLL_API Light
{
public:
	Object* Adornee;

	float Brightness = .01f;
	float Intensity;

	glm::vec4 Color;
	glm::vec3 Position;
	glm::vec3 Direction;

	Light(Camera& cam, glm::vec3 pos, glm::vec4 color);
	void Draw();
	void Destroy();
private:
	Camera* Cam;
	std::unique_ptr<Shader> ShaderProgram;

	/*std::unique_ptr<VAO> vao;
	std::unique_ptr<VBO> vbo;
	std::unique_ptr<EBO> ebo;*/

};


extern ENGINE_DLL_API std::vector<Light*> Lights;



#endif INSTANCES

