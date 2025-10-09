#ifndef CAMERA_CLASS
#define CAMERA_CLASS

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>

#include "Graphics/Shaders/Shader.h"

#ifdef ENGINE_DLL_EXPORTS
#define ENGINE_DLL_API __declspec(dllexport)
#else
#define ENGINE_DLL_API __declspec(dllimport)
#endif

class ENGINE_DLL_API Camera
{
	public:
		glm::vec3 Position;
		glm::vec3 Orientation = glm::vec3(0.0f, 0.0f, -0.1f);
		glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);
		glm::mat4 CameraMatrix = glm::mat4(1.0f);
		bool FirstClick = true;

		int width, height;

		float Speed = 0.1f;
		float Sensitivity = 100.0f;


		Camera(int width, int height, glm::vec3 position);

		void Matrix(Shader& Shader, const char* Uniform);
		void UpdateMatrix(float FOVdeg, float NearPlane, float FarPlane);
		void Inputs(GLFWwindow* window);

};

#endif