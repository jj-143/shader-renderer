#include "gl_handle.h"

#include "gl.h"

void FramebufferTrait::Create(GLuint& id) { glGenFramebuffers(1, &id); }
void FramebufferTrait::Destroy(GLuint id) { glDeleteFramebuffers(1, &id); }

void TextureTrait::Create(GLuint& id) { glGenTextures(1, &id); }
void TextureTrait::Destroy(GLuint id) { glDeleteTextures(1, &id); }
