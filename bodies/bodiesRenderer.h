#pragma once
#include "../buffers/arrayBuffer.h"
#include "../buffers/elementBuffer.h"
#include "../buffers/drawIndirectBuffer.h"
#include "../buffers/shaderStorageBuffer.h"
#include "../buffers/vertexArray.h"
#include "./body.h"


#include <vector>
// this one needs to handle:
// - BodyVerticiesBuffer
// - BodyTransformBuffer
class BodiesRenderer {
  private:

    ArrayBuffer<float> vbo = ArrayBuffer<float>(); // for object base vertices
    ElementBuffer ebo = ElementBuffer(); // in what order to draw vertices
    VertexArray<float> vao = VertexArray<float>(ebo, vbo);
    
    DrawIndirectBuffer ibo = DrawIndirectBuffer(); // gl_DrawId for each object (set of indices)
    ShaderStorageBuffer<BodyTransform> ssbo = ShaderStorageBuffer<BodyTransform>(); // for object transform, rotation
    
    std::vector<Body*> bodies; // list of bodies
  public:
    BodiesRenderer(){
      // fix all of these hardcoded stuff
      vao.setVetrexAttribPointer(GL_FLOAT, 0, 3, 3 * sizeof(float), 0); 
    }

    // should add a already exists check
    void addBody(Body &body);

    void draw(){
      vao.bind();
      vbo.bind();
      ebo.bind();
      ibo.bind();
      ssbo.bind();
      glMultiDrawElementsIndirect(GL_TRIANGLES, GL_UNSIGNED_INT, 0, this->bodies.size(), sizeof(DrawElementsIndirectCommand));
    }



};