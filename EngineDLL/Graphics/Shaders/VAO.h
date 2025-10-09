#ifndef VAO_H
#define VAO_H

#include <glad/glad.h>
#include "VBO.h"

#ifdef ENGINE_DLL_EXPORTS
#define ENGINE_DLL_API __declspec(dllexport)
#else
#define ENGINE_DLL_API __declspec(dllimport)
#endif

class ENGINE_DLL_API VAO
{
	public:
		GLuint ID;
		VAO();

		void LinkAttrib(VBO VBO, GLuint layout, GLuint NumComponents, GLenum Type, GLsizeiptr Stride, void* Offset);
		
		void Bind();
		void Unbind();
		void Release();
};

#endif // !VAO_H
