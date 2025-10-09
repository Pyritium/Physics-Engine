#ifndef VBO_H
#define VBO_H

#include <glad/glad.h>

#ifdef ENGINE_DLL_EXPORTS
#define ENGINE_DLL_API __declspec(dllexport)
#else
#define ENGINE_DLL_API __declspec(dllimport)
#endif

class ENGINE_DLL_API VBO
{
	public:
		GLuint ID;
		VBO(GLfloat* vertices, GLsizeiptr size);
		
		void Bind();
		void Unbind();
		void Release();
};

#endif 
