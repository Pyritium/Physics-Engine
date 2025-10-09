#include "Camera.h"
Camera::Camera(int width, int height, glm::vec3 position)
{
	Camera::width = width;
	Camera::height = height;
	Position = position;
}

void Camera::UpdateMatrix(float FOVdeg, float NearPlane, float FarPlane)
{
	glm::mat4 view = glm::mat4(1.0f);
	glm::mat4 projection = glm::mat4(1.0f);

	view = glm::lookAt(Position, Position + Orientation, Up);
	projection = glm::perspective(glm::radians(FOVdeg), (float)(width / height), NearPlane, FarPlane);

	CameraMatrix = projection * view;
}

void Camera::Matrix(Shader& Shader, const char* Uniform)
{
	glUniformMatrix4fv(glGetUniformLocation(Shader.ID, Uniform), 1, GL_FALSE, glm::value_ptr(CameraMatrix));
}

void Camera::Inputs(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
	{
		Position += Speed * Orientation;
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
	{
		Position += Speed/10 * -glm::normalize(glm::cross(Orientation, Up));
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
	{
		Position += Speed * -Orientation;
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
	{
		Position += Speed/10 * glm::normalize(glm::cross(Orientation, Up));
	}
	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
	{
		Position += Speed/10 * Up;
	}
	else if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
	{
		Position += Speed/10 * -Up;
	}
	if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
	{
		Speed = .4f;
	}
	else if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_RELEASE)
	{
		Speed = .1f;
	}


	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_2) == GLFW_PRESS)
	{
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);

		if (FirstClick)
		{
			glfwSetCursorPos(window, (width / 2), (height / 2));
			FirstClick = false;
		}

		double MouseX, MouseY;
		glfwGetCursorPos(window, &MouseX, &MouseY);

		float RotX = Sensitivity * (float)(MouseY - (height / 2)) / height; 
		float RotY = Sensitivity * (float)(MouseX - (width / 2)) / width;
		glm::vec3 NewOrientation = glm::rotate(Orientation, glm::radians(-RotX), glm::normalize(glm::cross(Orientation, Up)));

		if (!(glm::angle(NewOrientation, Up) <= glm::radians(5.0f) or glm::angle(NewOrientation, -Up) <= glm::radians(5.0f)))
		{
			Orientation = NewOrientation;
		}

		Orientation = glm::rotate(Orientation, glm::radians(-RotY), Up);

		glfwSetCursorPos(window, (width / 2), (height / 2));
	}
	else if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_2) == GLFW_RELEASE)
	{
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
		FirstClick = true;
	}
}
