#pragma once

#include <glad/glad.h>

class UniformBuffer {
public:
    UniformBuffer();

    ~UniformBuffer();

    void bind() const;

    static void unbind();

    void setData(GLsizeiptr size, const GLvoid *data) const;

private:
    GLuint id{};
};
