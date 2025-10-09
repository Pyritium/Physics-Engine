#pragma once
#include <GLFW/glfw3.h>
#include <gl/GL.h>
#include <glm/matrix.hpp>
#include <glm/vec3.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <array>

class CSpace {
private:
	struct SpaceStructure {
		glm::vec3 Position;
		glm::vec3 UpVector;
		glm::vec3 RightVector;
		glm::vec3 Rotation;

		SpaceStructure Init(float x, float y, float z)
		{
			if (x && y && z)
			{
				Position = glm::vec3(x, y, z);
			}

			return *this;
		};
		SpaceStructure(float x = 0, float y = 0, float z = 0) : Position(glm::vec3(x, y, z)), UpVector(glm::vec3(0, 1, 0)), RightVector(glm::vec3(1, 0, 0)), Rotation(glm::vec3(0, 0, 0)) {}
	};
public:
	SpaceStructure Space;

	void Init(float x, float y, float z)
	{
		Space.Init(x, y, z);
	};
	CSpace(float x = 0, float y = 0, float z = 0) : Space(x, y, z) {};
};