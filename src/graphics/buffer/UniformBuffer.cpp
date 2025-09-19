#include "UniformBuffer.hpp"

UniformBuffer::UniformBuffer() {
    glGenBuffers(1, &id);
}

UniformBuffer::~UniformBuffer() {
    glDeleteBuffers(1, &id);
}

void UniformBuffer::bind() const {
    glBindBuffer(GL_UNIFORM_BUFFER, id);
}

void UniformBuffer::unbind() {
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void UniformBuffer::setData(GLsizeiptr size, const GLvoid *data) const {
    bind();
    glBufferData(GL_UNIFORM_BUFFER, size, data, GL_DYNAMIC_DRAW);
    unbind();
}
