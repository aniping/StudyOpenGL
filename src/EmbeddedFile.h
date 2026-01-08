//
// Created by Administrator on 2025/12/29.
//

#ifndef EMBEDDEDFILE_H
#define EMBEDDEDFILE_H

#include <windows.h>

struct EmbeddedFile {
    const unsigned char *data;
    size_t size;

    [[nodiscard]] std::string ToString() const {
        char ret[size + 1];
        for (int i = 0; i < size; i++) {
            ret[i] = data[i];
        }
        ret[size] = '\0';
        return ret;
    }
};

inline EmbeddedFile GetEmbeddedFile(const int resourceId, const char *type) {
    const auto hRes = FindResource(nullptr, MAKEINTRESOURCE(resourceId), type);
    if (!hRes) {
        return {nullptr, 0};
    }
    const HGLOBAL hMem = LoadResource(nullptr, hRes);
    return {
        static_cast<unsigned char *>(LockResource(hMem)),
        static_cast<size_t>(SizeofResource(nullptr, hRes))
    };
}

inline GLuint ConfigTexture(const EmbeddedFile pic)
{
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    // All upcoming GL_TEXTURE_2D operations now have effect on our texture object
    // Set our texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // Set texture wrapping to GL_REPEAT
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // Set texture filtering
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // Load, create texture and generate mipmaps
    int width, height;
    auto *image = SOIL_load_image_from_memory(pic.data, static_cast<int>(pic.size), &width, &height, nullptr, SOIL_LOAD_RGB);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, image);
    glGenerateMipmap(GL_TEXTURE_2D);
    SOIL_free_image_data(image);
    // Unbind texture when done, so we won't accidentally mess up our texture.
    glBindTexture(GL_TEXTURE_2D, 0);
    return texture;
}

// Loads a cubemap texture from 6 individual texture faces
// Order should be:
// +X (right)
// -X (left)
// +Y (top)
// -Y (bottom)
// +Z (front)
// -Z (back)
inline GLuint LoadCubeMap(const std::vector<int> &faces)
{
    GLuint textureID;
    glGenTextures(1, &textureID);

    int width, height;
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);
    for (int i = 0; i < faces.size(); i++) {
        auto [data, size] = GetEmbeddedFile(faces[i], "PNG");
        unsigned char *image = SOIL_load_image_from_memory(data, size, &width, &height, 0, SOIL_LOAD_RGB);
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, image);
        SOIL_free_image_data(image);
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

    return textureID;
}

#endif // EMBEDDEDFILE_H
