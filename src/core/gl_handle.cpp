#include "gl_handle.h"

#include "gl.h"

void BufferTrait::Create(GLuint& id) { glGenBuffers(1, &id); }
void BufferTrait::Destroy(GLuint id) { glDeleteBuffers(1, &id); }

void FramebufferTrait::Create(GLuint& id) { glGenFramebuffers(1, &id); }
void FramebufferTrait::Destroy(GLuint id) { glDeleteFramebuffers(1, &id); }

void TextureTrait::Create(GLuint& id) { glGenTextures(1, &id); }
void TextureTrait::Destroy(GLuint id) { glDeleteTextures(1, &id); }

void VAOTrait::Create(GLuint& id) { glGenVertexArrays(1, &id); }
void VAOTrait::Destroy(GLuint id) { glDeleteVertexArrays(1, &id); }
