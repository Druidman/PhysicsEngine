#include "buffer.h"

#ifndef SHADER_STORAGE_BUFFER_H
#define SHADER_STORAGE_BUFFER_H
template <typename T>
class ShaderStorageBuffer : public Buffer<T, GL_SHADER_STORAGE_BUFFER>  {
  public:
    // using Buffer<T, GL_SHADER_STORAGE_BUFFER>::Buffer;

    ShaderStorageBuffer(uint binding) : Buffer<T, GL_SHADER_STORAGE_BUFFER>(){
      
      glBindBufferBase(GL_SHADER_STORAGE_BUFFER, binding, this->id());
    }

};
#endif