//#define _CRT_SECURE_NO_WARNINGS
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>

#include <raymath.h>

#include <cassert>
#include <iostream>
#include <vector>

#include "Texture.h"
#include "Shader.h"
#include "Mesh.h"

void APIENTRY DebugCallback(GLenum source, GLenum type, unsigned int id, GLenum severity, GLsizei length, const char* message, const void* userParam);
void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

enum ShaderVertexAttribute : int
{
    ATTRIBUTE_POSITIONS,
    ATTRIBUTE_NORMALS,
    ATTRIBUTE_TCOORDS
};

enum ObjectType
{
    OBJ_PLANE,
    OBJ_SPHERE,
    OBJ_HEAD,
    OBJ_CAR,
    OBJ_TYPE_COUNT
};

struct App
{
    GLFWwindow* window;
    int object_index;
    int attribute_color;
    int color_space;
};

void Init(App* app);

int main()
{
    App app{};
    app.attribute_color = ATTRIBUTE_TCOORDS + 1;
    app.object_index = OBJ_TYPE_COUNT - 1;
    Init(&app);

    int width, height;
    glfwGetWindowSize(app.window, &width, &height);

    Mesh meshes[OBJ_TYPE_COUNT];
    LoadMeshPlane(&meshes[0]);
    LoadMeshSphere(&meshes[1]);
    LoadMeshObj(&meshes[2], "./assets/meshes/head.obj");
    LoadMeshObj(&meshes[3], "./assets/meshes/ct4.obj");

    //Shader shader = LoadShader("./assets/shaders/a3_mesh.vert", "./assets/shaders/a3_mesh.frag");
    Shader shader = LoadShader("./assets/shaders/a3_mesh.vert", "./assets/shaders/a4_textures.frag");
    Texture test_texture = LoadTexture("./assets/textures/test.png");
    Texture head_texture = LoadTexture("./assets/textures/head.png");
    Texture car_texture_red = LoadTexture("./assets/textures/ct4_red.png");
    Texture car_texture_orange = LoadTexture("./assets/textures/ct4_orange.png");

    glEnable(GL_DEPTH_TEST);
    while (!glfwWindowShouldClose(app.window))
    {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClearDepth(1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        static float animate_z = 0.0f;

        Matrix translation = MatrixTranslate(0.0f, 0.0f, 5.0f + (sinf(glfwGetTime()) * 3.0f) * animate_z);;
        Matrix rotation = MatrixRotateY(glfwGetTime() * 00.0f * DEG2RAD);
        Matrix world = rotation * translation;
        Matrix view = MatrixLookAt({ 15.0f, 15.0f, 20.0f }, { 0.0f, 0.0f, 0.0f }, Vector3UnitY);
        //Matrix proj = MatrixOrtho(-10.0, 10.0, -10.0, 10.0, 0.1, 10.0);                   // 2D projection (objects appear the same size regardless of distance from the camera)
        Matrix proj = MatrixPerspective(PI * 0.5f, (width / (float)height), 0.1, 100.0);    // 3D projection (objects closer to the camera appear bigger)
        Matrix mvp = world * view * proj;

        BindShader(shader);

        SendMatrix(world, "u_world");
        SendMatrix(mvp, "u_mvp");
        SendFloat(sinf(glfwGetTime()) * 0.5f + 0.5f, "u_interpolation");

        int texture_unit_a = 3;
        int texture_unit_b = 4;
        SendInt(texture_unit_a, "u_texture_a");
        SendInt(texture_unit_b, "u_texture_b");

        BindTexture(car_texture_red, texture_unit_a);
        BindTexture(car_texture_orange, texture_unit_b);

        Mesh& mesh = meshes[app.object_index];
        glBindVertexArray(mesh.vao);
        glDrawArrays(GL_TRIANGLES, 0, mesh.index_count);
        UnbindTexture(car_texture_red, texture_unit_a);
        UnbindTexture(car_texture_orange, texture_unit_b);
        UnbindShader(shader);

        glfwSwapBuffers(app.window);
        glfwPollEvents();
    }

    for (int i = 0; i < OBJ_TYPE_COUNT; i++)
        UnloadMesh(&meshes[i]);

    UnloadTexture(&head_texture);
    UnloadTexture(&test_texture);
    UnloadShader(&shader);

    glfwTerminate();
    return 0;
}

void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    App* app = (App*)glfwGetWindowUserPointer(window);

    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }

    if (key == GLFW_KEY_TAB && action == GLFW_PRESS)
    {
        ++app->object_index %= OBJ_TYPE_COUNT;
    }

    if (key == GLFW_KEY_C && action == GLFW_PRESS)
    {
        ++app->attribute_color %= 4;
    }
    if (key == GLFW_KEY_V && action == GLFW_PRESS)
    {
        ++app->color_space %= 2;
    }
}

void Init(App* app)
{
    assert(glfwInit() == GLFW_TRUE);

    // Request certain OpenGL features
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef NDEBUG
    // Don't make a debug context if in release mode
#else
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
#endif

    app->window = glfwCreateWindow(1600, 900, "Graphics 1", nullptr, nullptr);
    assert(app->window != nullptr);

    glfwSetWindowUserPointer(app->window, app);
    glfwSetKeyCallback(app->window, KeyCallback);

    glfwMakeContextCurrent(app->window);
    assert(gladLoadGLLoader((GLADloadproc)glfwGetProcAddress) == true);

#ifdef NDEBUG
#else
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(DebugCallback, nullptr);
#endif
}

void APIENTRY DebugCallback(GLenum source, GLenum type, unsigned int id, GLenum severity, GLsizei length, const char* message, const void* userParam)
{
    // ignore non-significant error/warning codes
    if (id == 131169 || id == 131185 || id == 131218 || id == 131204) return;

    std::cout << "---------------" << std::endl;
    std::cout << "Debug message (" << id << "): " << message << std::endl;

    switch (source)
    {
    case GL_DEBUG_SOURCE_API:             std::cout << "Source: API"; break;
    case GL_DEBUG_SOURCE_WINDOW_SYSTEM:   std::cout << "Source: Window System"; break;
    case GL_DEBUG_SOURCE_SHADER_COMPILER: std::cout << "Source: Shader Compiler"; break;
    case GL_DEBUG_SOURCE_THIRD_PARTY:     std::cout << "Source: Third Party"; break;
    case GL_DEBUG_SOURCE_APPLICATION:     std::cout << "Source: Application"; break;
    case GL_DEBUG_SOURCE_OTHER:           std::cout << "Source: Other"; break;
    } std::cout << std::endl;

    switch (type)
    {
    case GL_DEBUG_TYPE_ERROR:               std::cout << "Type: Error"; break;
    case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR: std::cout << "Type: Deprecated Behaviour"; break;
    case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:  std::cout << "Type: Undefined Behaviour"; break;
    case GL_DEBUG_TYPE_PORTABILITY:         std::cout << "Type: Portability"; break;
    case GL_DEBUG_TYPE_PERFORMANCE:         std::cout << "Type: Performance"; break;
    case GL_DEBUG_TYPE_MARKER:              std::cout << "Type: Marker"; break;
    case GL_DEBUG_TYPE_PUSH_GROUP:          std::cout << "Type: Push Group"; break;
    case GL_DEBUG_TYPE_POP_GROUP:           std::cout << "Type: Pop Group"; break;
    case GL_DEBUG_TYPE_OTHER:               std::cout << "Type: Other"; break;
    } std::cout << std::endl;

    switch (severity)
    {
    case GL_DEBUG_SEVERITY_HIGH:         std::cout << "Severity: high"; break;
    case GL_DEBUG_SEVERITY_MEDIUM:       std::cout << "Severity: medium"; break;
    case GL_DEBUG_SEVERITY_LOW:          std::cout << "Severity: low"; break;
    case GL_DEBUG_SEVERITY_NOTIFICATION: std::cout << "Severity: notification"; break;
    } std::cout << std::endl;
    std::cout << std::endl;
}