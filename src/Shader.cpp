#include "Shader.h"
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cassert>

// Bonus exercise: upgrade this system to track Shader structs so GetUniformLocation searches a map to see if the location handle exists
//std::map<const char*, GLuint> uniforms;
static GLuint f_active_program = GL_NONE;
static GLint GetUniformLocation(const char* name);

GLuint LoadShaderSource(GLint type, const char* path);
GLuint LoadProgram(GLuint vs, GLuint fs);

Shader LoadShader(const char* path_vs, const char* path_fs)
{
    GLuint vs = LoadShaderSource(GL_VERTEX_SHADER, path_vs);
    GLuint fs = LoadShaderSource(GL_FRAGMENT_SHADER, path_fs);

    Shader shader{};
    shader.id = LoadProgram(vs, fs);
    return shader;
}

void UnloadShader(Shader* shader)
{
}

void BindShader(Shader shader)
{
    assert(f_active_program == GL_NONE);
    f_active_program = shader.id;
    glUseProgram(shader.id);
}

void UnbindShader(Shader shader)
{
    assert(f_active_program != GL_NONE);
    f_active_program = GL_NONE;
    glUseProgram(GL_NONE);
}

void SendInt(int value, const char* name)
{
    GLint location = GetUniformLocation(name);
    glUniform1i(location, value);
}

void SendFloat(float value, const char* name)
{
    GLint location = GetUniformLocation(name);
    glUniform1f(location, value);
}

void SendVector2(Vector2 value, const char* name)
{
    GLint location = GetUniformLocation(name);
    glUniform2f(location, value.x, value.y);
}

void SendVector3(Vector3 value, const char* name)
{
    GLint location = GetUniformLocation(name);
    glUniform3f(location, value.x, value.y, value.z);
}

void SendMatrix(Matrix value, const char* name)
{
    GLint location = GetUniformLocation(name);
    glUniformMatrix4fv(location, 1, GL_FALSE, MatrixToFloat(value));
}

GLint GetUniformLocation(const char* name)
{
    GLint location = glGetUniformLocation(f_active_program, name);
    //assert(location >= 0);
    // Optionally, you can change this to be an if-statement that logs a warning if you'd prefer not to crash your program
    return location;
}

static GLuint LoadShaderSource(GLint type, const char* path)
{
    GLuint shader = GL_NONE;
    try
    {
        // Load text file
        std::ifstream file;
        file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        file.open(path);

        // Interpret the file as a giant string
        std::stringstream stream;
        stream << file.rdbuf();
        file.close();

        // Verify shader type matches shader file extension
        const char* ext = strrchr(path, '.');
        switch (type)
        {
        case GL_VERTEX_SHADER:
            assert(strcmp(ext, ".vert") == 0);
            break;

        case GL_FRAGMENT_SHADER:
            assert(strcmp(ext, ".frag") == 0);
            break;
        default:
            assert(false, "Invalid shader type");
            break;
        }

        // Compile text as a shader
        std::string str = stream.str();
        const char* src = str.c_str();
        shader = glCreateShader(type);
        glShaderSource(shader, 1, &src, NULL);
        glCompileShader(shader);

        // Check for compilation errors
        GLint success;
        GLchar infoLog[512];
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (success)
        {
            std::cout << "Shader " << path << " compiled successfully!" << std::endl;
        }
        else
        {
            glGetShaderInfoLog(shader, 512, NULL, infoLog);
            std::cout << "Shader failed to compile: \n" << infoLog << std::endl;
        }
    }
    catch (std::ifstream::failure& e)
    {
        std::cout << "Shader (" << path << ") not found: " << e.what() << std::endl;
    }

    return shader;
}

static GLuint LoadProgram(GLuint vs, GLuint fs)
{
    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    // Check for linking errors
    int success;
    char infoLog[512];
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (success)
    {
        std::cout << "Shader program linked successfully!" << std::endl;
    }
    else
    {
        program = GL_NONE;
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }

    return program;
}