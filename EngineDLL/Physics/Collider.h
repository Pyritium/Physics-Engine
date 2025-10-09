#ifndef COLLIDER_H
#define COLLIDER_H

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/random.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/normal.hpp>
#include <glm/gtx/vector_angle.hpp>
#include <glm/gtx/euler_angles.hpp>
#include <glm/gtc/quaternion.hpp>

#include <tuple>
#include <vector>

template <typename Container>
int GetElement(const Container& arr, int size, int index);
float CalculateVolume(const std::vector<GLfloat>& vertices, const std::vector<GLuint>& indices);

class Object;

struct Simplex
{
	std::vector<glm::vec3> Points;
	//glm::vec3 Direction;
	
	//Simplex() {};
};

struct CollisionData
{
	// Each correspond to each polyhedra, A = first polyhedra, B = second.
	glm::vec3 Point;
	glm::vec3 CollisionNormal;

	float Penetration;
	bool Colliding;

	Simplex SimplexInstance;
};

class Collider
{
public:
	//Collider(std::vector<GLfloat> vertices);

	static CollisionData SeparatingAxisTheorem(std::vector<GLfloat> Vertices, std::vector<GLuint> indices, std::vector<GLfloat> Other, std::vector<GLuint> oindices);
	static CollisionData GilbertJohnsonKeerthi(Object*& obj, Object*& other);
private:
	static std::tuple<float, float> ProjectVertices(std::vector<GLfloat> vertices, glm::vec3 axis);
	static void ExpandingPolytopeAlgorithm(Object*& obj, Object*& other, CollisionData& data);

	Collider() {};

	//std::vector<GLfloat> Vertices;
};

#endif