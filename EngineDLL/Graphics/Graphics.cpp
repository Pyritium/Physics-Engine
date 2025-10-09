#include "Graphics.h"
#include <iostream>
Graphics::Graphics()
{

}

bool Graphics::init(int Width, int Height)
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	
	//Set the GLFW window pointer upon initialization call to
	window = glfwCreateWindow(Width, Height, "Engine Test", NULL, NULL);

	//Check if window creation fails, assert false if true
	if (!window) {
		////std::cout << "Failed window creation" << std::endl;
		glfwTerminate();
		return false;
	}
	////std::cout << window << " for DLL" << std::endl;
	glfwMakeContextCurrent(window);
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		////std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	return true;
}

bool Graphics::release()
{
	// Release the window & glfw
	glfwDestroyWindow(window);
	glfwTerminate();
	return false;
}

bool Graphics::ShouldClose()
{
	// Return if the window should close;
	return glfwWindowShouldClose(window);
}

Graphics::~Graphics()
{
}
