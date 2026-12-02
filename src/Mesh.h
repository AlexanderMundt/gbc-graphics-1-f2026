#pragma once
#include <glad/glad.h>
#include <raymath.h>
#include <vector>

struct Mesh
{
    std::vector<Vector3> positions;
    std::vector<Vector3> normals;
    std::vector<Vector2> tcoords;
    int index_count;

    GLuint vao;
    GLuint vbo_positions;
    GLuint vbo_normals;
    GLuint vbo_tcoords;
};

void LoadMeshPlane(Mesh* mesh);
void LoadMeshSphere(Mesh* mesh);
void LoadMeshObj(Mesh* mesh, const char* path);
void UnloadMesh(Mesh* mesh);
