#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cerrno>

#ifdef ENGINE_DLL_EXPORTS
#define ENGINE_DLL_API __declspec(dllexport)
#else
#define ENGINE_DLL_API __declspec(dllimport)
#endif


std::string GetFileContents(const char* filename);


class ENGINE_DLL_API Shader
{
	public:
		GLuint ID;
		Shader(const char* VertexFile, const char* FragFile);

		void Activate();
		void Release();
};

#endif
