#include "VAO.h"

VAO::VAO()
{
	glGenVertexArrays(1, &ID);
};


void VAO::LinkAttrib(VBO VBO, GLuint layout, GLuint NumComponents, GLenum Type, GLsizeiptr Stride, void* Offset)
{
	VBO.Bind();
	glVertexAttribPointer(layout, NumComponents, Type, GL_FALSE, Stride, Offset);
	glEnableVertexAttribArray(layout);
	VBO.Unbind();
}


void VAO::Bind()
{
	glBindVertexArray(ID);
};

void VAO::Unbind()
{
	glBindVertexArray(0);
};

void VAO::Release()
{
	glDeleteVertexArrays(1, &ID);
}