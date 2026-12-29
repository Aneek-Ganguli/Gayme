//
// Created by Reall on 28-Dec-26.
//

#include "Model.h"

#include <iostream>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

using namespace Engine;

Model Engine::loadModel(const char *path) {
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs);

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        std::cerr << "ERROR::ASSIMP::" << importer.GetErrorString() << std::endl;
        return {};
    }

    Model vertices;

    for (size_t i = 0; i < scene->mNumMeshes; ++i) {
        const auto& mesh = scene->mMeshes[i];

        // Process vertices
        for (size_t j = 0; j < mesh->mNumVertices; ++j) {
            Vertex vertex;
            // glm::vec3 vertex;
            // glm::vec3 color;
            vertex.position = { mesh->mVertices[j].x, mesh->mVertices[j].y, mesh->mVertices[j].z };
            // vertex.texCoord = mesh->mTextureCoords[0] ? glm::vec2{ mesh->mTextureCoords[0][j].x, mesh->mTextureCoords[0][j].y } : glm::vec2{ 0.0f, 0.0f };
            vertex.color = { 1.0f, 1.0f, 1.0f}; // Default white color
            // vertex.normal = mesh->HasNormals() ? glm::vec3{ mesh->mNormals[j].x, mesh->mNormals[j].y, mesh->mNormals[j].z } : glm::vec3{ 0.0f, 0.0f, 1.0f }; // Default normal if not present
            // vertices.vertices.push_back(vertex);
            // vertices.colors.push_back(color);
            // vertices.push_back(vertex);
            vertices.vertices.push_back(vertex);
        }

        // Process indices
        for (size_t j = 0; j < mesh->mNumFaces; ++j) {
            const auto& face = mesh->mFaces[j];
            for (size_t k = 0; k < face.mNumIndices; ++k) {
                vertices.indices.push_back(face.mIndices[k]);
            }
        }
    }

    // generateNormals(vertices, indices);

    return vertices;
}
