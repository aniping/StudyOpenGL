//
// Created by Administrator on 2026/1/1.
//

#ifndef MESH_H
#define MESH_H

#define GLEW_STATIC
#include <GL/glew.h>

#include <vector>
#include "Shader.h"

#include <assimp/Importer.hpp>

#include <glm/glm.hpp>

struct Vertex
{
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

struct Texture
{
    GLuint id;
    std::string type;
    aiString path;
};

class Mesh {
public:
    std::vector<Vertex> vertices;
    std::vector<GLuint> indices;
    std::vector<Texture> textures;
    Mesh(std::vector<Vertex> vertices, std::vector<GLuint> indices, std::vector<Texture> texture);
    void Draw(Shader shader);

private:
    GLuint VAO, VBO, EBO;
    void setupMesh();
};



#endif //MESH_H
