#ifndef ENUM_LIBRARY
#define ENUM_LIBRARY

#include <iostream>
#include <unordered_map>
#include <vector>
#include <set>
#include <string>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>
#include "Graphics/Texture.h"

#include <Eigen/Sparse>
#include <Eigen/IterativeLinearSolvers>

typedef Eigen::SparseMatrix<double> SparseMatrix;
typedef Eigen::VectorXd VectorXd;

#ifdef ENGINE_DLL_EXPORTS
#define ENGINE_DLL_API __declspec(dllexport)
#else
#define ENGINE_DLL_API __declspec(dllimport)
#endif

#define PI 3.14159265359


struct MaterialValues
{
	// Lighting attenuation values
	float Constant;
	float Linear;
	float Quadratic;

	float Density;

	std::string TextureImage;
};

enum class Material
{
	Polymer,
	Metal,
};

const std::unordered_map<Material, MaterialValues> MaterialData = {
	{
		Material::Polymer,
		{
			.2f,
			.35f,
			.0001f,
			5.0f,
			"",
		},
	},

	{
		Material::Metal,
		{
			.15f,
			.2f,
			.0001f,
			30.0f,
			"Textures\\Metal.png"
		},
	}
};

struct HalfEdge;

struct Face
{
	Face(HalfEdge* halfedge);

	HalfEdge* Edge;
	int Index;
};

struct Vertice
{
	Vertice(glm::vec3 p, int i);
	~Vertice();
	glm::vec3 Point;
	glm::vec2 UV;
	int ID;
};

std::vector<GLfloat> CalculateTextureCoordinates(int NumberOfVertices, std::vector<GLfloat>& Vertices, std::vector<GLuint>& Indices);
std::vector<GLfloat> ComputeUVCoordinates(std::vector<Face*>& faces, std::vector<HalfEdge*>& edges, int NumVertNumberOfVertices);
std::vector<GLfloat> CalculateUVCoordinatesLSCM(std::vector<Face*>& faces, std::vector<HalfEdge*>& edges, int NumberOfVertices);
void AssignHalfEdges(std::vector<HalfEdge*>& HalfEdges);
void AssignNextPrevEdges(std::vector<HalfEdge*>& HES, int Indices);
bool IsMultiple(int number, int multiple);
bool IsBoundary(HalfEdge* HalfEdge);


//HalfEdge* FindNextBoundaryHalfEdge(HalfEdge* CurrentEdge);

struct HalfEdge
{
	HalfEdge(Vertice& v, const glm::vec3 normal, Face* face, int index);
	//float Angle;
	//float Weight;
	int Index;
	bool Boundary = false;

	glm::vec2 UV; // Set to StartVertex's X & Z For X & Y

	Vertice* Vertex = nullptr; // X,Y,Z : stores the vertex data
	glm::vec3 Normal; // Normal of the triangle, so for every 3 vertices

	HalfEdge* Next; // Would just be the next HalfEdge that comes from it, so for instance we can do a circular set
	HalfEdge* Prev; // e.g. Edge1.Next -> Edge2, Edge2.Next -> Edge3, & Edge3.Next -> Edge1, and this links the half-edges together to form the face's 
	                // boundary loop
	HalfEdge* Twin; 
	Face* CurrentFace;

	float GetLength();
};



enum class Shape
{
	Sphere,
	Cube,
	Triangle,
	Pyramid,
	Square
};

struct MeshData {
	std::vector<GLfloat> vertices;
	std::vector<GLuint> indices;
	std::vector<GLfloat> texcoords = {};
};

/*
Working 3D Cube

{
			// Front face
				-0.5f, -0.5f, 0.5f,    // Bottom left
				0.5f, -0.5f, 0.5f,     // Bottom right
				0.5f, 0.5f, 0.5f,      // Top right
				-0.5f, 0.5f, 0.5f,     // Top left

				// Back face
				-0.5f, -0.5f, -0.5f,   // Bottom left
				0.5f, -0.5f, -0.5f,    // Bottom right
				0.5f, 0.5f, -0.5f,     // Top right
				-0.5f, 0.5f, -0.5f,    // Top left

				// Left face
				-0.5f, -0.5f, -0.5f,   // Bottom left
				-0.5f, 0.5f, -0.5f,    // Top left
				-0.5f, 0.5f, 0.5f,     // Top right
				-0.5f, -0.5f, 0.5f,    // Bottom right

				// Right face
				0.5f, -0.5f, -0.5f,    // Bottom left
				0.5f, 0.5f, -0.5f,     // Top left
				0.5f, 0.5f, 0.5f,      // Top right
				0.5f, -0.5f, 0.5f,     // Bottom right

				// Top face
				-0.5f, 0.5f, -0.5f,    // Bottom left
				0.5f, 0.5f, -0.5f,     // Bottom right
				0.5f, 0.5f, 0.5f,      // Top right
				-0.5f, 0.5f, 0.5f,     // Top left

				// Bottom face
				-0.5f, -0.5f, -0.5f,   // Bottom left
				0.5f, -0.5f, -0.5f,    // Bottom right
				0.5f, -0.5f, 0.5f,     // Top right
				-0.5f, -0.5f, 0.5f     // Top left
			},

			{
				// Front face
				0, 1, 2,    // Triangle 1
				2, 3, 0,    // Triangle 2

				// Back face
				4, 6, 5,    // Triangle 1 (Reversed order)
				6, 4, 7,    // Triangle 2 (Reversed order)

				// Left face
				8, 10, 9,   // Triangle 1 (Reversed order)
				10, 8, 11,  // Triangle 2 (Reversed order)

				// Right face
				12, 13, 14, // Triangle 1
				14, 15, 12, // Triangle 2

				// Top face
				16, 18, 17, // Triangle 1 (Reversed order)
				18, 16, 19, // Triangle 2 (Reversed order)

				// Bottom face
				20, 21, 22, // Triangle 1 (Fixed order)
				22, 23, 20  // Triangle 2 (Fixed order)
			 },

*/

const std::unordered_map<Shape, MeshData> ShapeData = {
	{Shape::Pyramid,
		{
			{
				-0.5f, 0.0f,  0.5f,
				-0.5f, 0.0f, -0.5f,
				 0.5f, 0.0f, -0.5f,
				 0.5f, 0.0f,  0.5f,
				 0.0f, 0.8f,  0.0f,
			},

			{
				0, 1, 2,
				0, 2, 3,
				0, 1, 4,
				1, 2, 4,
				2, 3, 4,
				3, 0, 4
			},

			{
				0.0f, 0.0f,
				5.0f, 0.0f,
				0.0f, 0.0f,
				5.0f, 0.0f,
				2.5f, 5.0f
			}
		},
	},

	{Shape::Cube,
		{
			{
				// Front face
					-0.5f, -0.5f, 0.5f,    // Bottom left
					0.5f, -0.5f, 0.5f,     // Bottom right
					0.5f, 0.5f, 0.5f,      // Top right
					-0.5f, 0.5f, 0.5f,     // Top left

					// Back face
					-0.5f, -0.5f, -0.5f,   // Bottom left
					0.5f, -0.5f, -0.5f,    // Bottom right
					0.5f, 0.5f, -0.5f,     // Top right
					-0.5f, 0.5f, -0.5f,    // Top left

					// Left face
					-0.5f, -0.5f, -0.5f,   // Bottom left
					-0.5f, 0.5f, -0.5f,    // Top left
					-0.5f, 0.5f, 0.5f,     // Top right
					-0.5f, -0.5f, 0.5f,    // Bottom right

					// Right face
					0.5f, -0.5f, -0.5f,    // Bottom left
					0.5f, 0.5f, -0.5f,     // Top left
					0.5f, 0.5f, 0.5f,      // Top right
					0.5f, -0.5f, 0.5f,     // Bottom right

					// Top face
					-0.5f, 0.5f, -0.5f,    // Bottom left
					0.5f, 0.5f, -0.5f,     // Bottom right
					0.5f, 0.5f, 0.5f,      // Top right
					-0.5f, 0.5f, 0.5f,     // Top left

					// Bottom face
					-0.5f, -0.5f, -0.5f,   // Bottom left
					0.5f, -0.5f, -0.5f,    // Bottom right
					0.5f, -0.5f, 0.5f,     // Top right
					-0.5f, -0.5f, 0.5f     // Top left
				},

				{
					// Front face
					0, 1, 2,    // Triangle 1
					2, 3, 0,    // Triangle 2

					// Back face
					4, 6, 5,    // Triangle 1 (Reversed order)
					6, 4, 7,    // Triangle 2 (Reversed order)

					// Left face
					8, 10, 9,   // Triangle 1 (Reversed order)
					10, 8, 11,  // Triangle 2 (Reversed order)

					// Right face
					12, 13, 14, // Triangle 1
					14, 15, 12, // Triangle 2

					// Top face
					16, 18, 17, // Triangle 1 (Reversed order)
					18, 16, 19, // Triangle 2 (Reversed order)

					// Bottom face
					20, 21, 22, // Triangle 1 (Fixed order)
					22, 23, 20  // Triangle 2 (Fixed order)
				 },
					
				{
					// Front
					0.0, 0.0,
					1.0, 0.0,
					1.0, 1.0,
					0.0, 1.0,
					
					// Back
					0.0, 0.0,
					1.0, 0.0,
					1.0, 1.0,
					0.0, 1.0,

					// Right
					1.0, 0.0,
					1.0, 1.0,
					0.0, 1.0,
					0.0, 0.0,

					// Left
					1.0, 0.0,
					1.0, 1.0,
					0.0, 1.0,
					0.0, 0.0,

					// Top
					1.0, 1.0,
					0.0, 1.0,
					0.0, 0.0,
					1.0, 0.0,

					// Bottom
					1.0, 0.0,
					0.0, 0.0,
					0.0, 1.0,
					1.0, 1.0,
				},
		},
    },

	{Shape::Sphere,
		{
			{
				-0.5f, -0.5f, 0.5f,
				 0.5f, -0.5f, 0.5f,
				 0.5f,  0.5f, 0.5f,
				-0.5f,  0.5f, 0.5f,
				// Back face
				-0.5f, -0.5f, -0.5f,
				 0.5f, -0.5f, -0.5f,
				 0.5f,  0.5f, -0.5f,
				-0.5f,  0.5f, -0.5f,
				// Left face
				-0.5f, -0.5f,  0.5f,
				-0.5f, -0.5f, -0.5f,
				-0.5f,  0.5f, -0.5f,
				-0.5f,  0.5f,  0.5f,
				// Right face
				 0.5f, -0.5f,  0.5f,
				 0.5f, -0.5f, -0.5f,
				 0.5f,  0.5f, -0.5f,
				 0.5f,  0.5f,  0.5f,
				 // Top face
				 -0.5f,  0.5f,  0.5f,
				  0.5f,  0.5f,  0.5f,
				  0.5f,  0.5f, -0.5f,
				 -0.5f,  0.5f, -0.5f,
				 // Bottom face
				 -0.5f, -0.5f,  0.5f,
				  0.5f, -0.5f,  0.5f,
				  0.5f, -0.5f, -0.5f,
				 -0.5f, -0.5f, -0.5f
			},

			{
				// Front face
				  0, 1, 2,
				  2, 3, 0,
				  // Back face
				  4, 6, 5,
				  6, 4, 7,
				  // Left face
				  8, 10, 9,
				  10, 8, 11,

				  // Right face
				  12, 13, 14,
				  14, 15, 12,
				  // Top face
				  16, 17, 18,
				  18, 19, 16,

				  // Bottom face
				  20, 22, 21,
				  22, 20, 23,
			}
		},
	},

	{ Shape::Square,
		{
			{
				-0.5f, -0.5f, 0.0f,
				 0.5f, -0.5f, 0.0f,
				 0.5f,  0.5f, 0.0f,
				-0.5f,  0.5f, 0.0f
			},

			{
				0, 1, 2,
				2, 3, 0
			},

		},
	},
};


#endif