//
// Created by lorrion on 2025/12/26.
//

#ifndef OPENGL_SHADER_H
#define OPENGL_SHADER_H

#include <string>

class Shader {
public:
    unsigned int Program;

    // Constructor generates the shader on the fly
    Shader(const std::string &vertexTxt, const std::string &fragmentTxt);

    // Uses the current shader
    void Use() const;

private:
    Shader(const char *vertexPath, const char *fragmentPath);
};


#endif //OPENGL_SHADER_H
