#pragma once
#include <glad/glad.h>

class Shader;

class PostProcessPass 
{
public:
	PostProcessPass(GLuint outputFbo, GLuint fullscreenVao);
	void Execute(GLuint inputTexture, Shader& shader) const;

private:
	GLuint outputFbo_;
	GLuint fullscreenVao_;
};