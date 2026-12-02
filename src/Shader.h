#pragma once
#include <glad/glad.h>
#include <raymath.h>

struct Shader
{
	GLuint id;
};

Shader LoadShader(const char* path_vs, const char* path_fs);
void UnloadShader(Shader* shader);

void BindShader(Shader shader);
void UnbindShader(Shader shader);

void SendInt(int value, const char* name);
void SendFloat(float value, const char* name);
void SendVector2(Vector2 value, const char* name);
void SendVector3(Vector3 value, const char* name);
void SendMatrix(Matrix value, const char* name);