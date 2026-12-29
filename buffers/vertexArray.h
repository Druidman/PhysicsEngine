#pragma once
#include "../vendor/glad/glad.h"
#include "../vendor/glm/glm.hpp"
#include "elementBuffer.h"
#include "arrayBuffer.h"

template <typename T>
class VertexArray{
  private:
    GLuint binding;
    ElementBuffer &ebo;
    ArrayBuffer<T> &vbo;
    
  public: 
    VertexArray(ElementBuffer &ebo, ArrayBuffer<T> &vbo) : ebo(ebo), vbo(vbo){
      glGenVertexArrays(1, &binding); 
      bind();
      ebo.bind();
      vbo.bind();
    };
    void bind(){
      glBindVertexArray(binding);
      
    }
    
    void setVetrexAttribPointer(GLuint type, uint index, uint count, size_t stride, size_t offset){
      bind();
      vbo.bind();
      glVertexAttribPointer(index, count, type, GL_FALSE, stride, (void*)offset);
      glEnableVertexAttribArray(index); 
      
    }

  
};