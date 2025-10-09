#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>


#ifdef ENGINE_DLL_EXPORTS
#define ENGINE_DLL_API __declspec(dllexport)
#else
#define ENGINE_DLL_API __declspec(dllimport)
#endif

class ENGINE_DLL_API Graphics
{
public:
	Graphics();
	bool init(int Width, int Height);
	bool release();
	bool ShouldClose();
	~Graphics();

	GLFWwindow* window;
};

