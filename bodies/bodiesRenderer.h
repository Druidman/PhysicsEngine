#pragma once
#include "../buffers/arrayBuffer.h"
#include "../buffers/elementBuffer.h"
#include "../buffers/drawIndirectBuffer.h"
#include "../buffers/shaderStorageBuffer.h"
#include "../buffers/vertexArray.h"


#include <unordered_map>
#include <vector>
#include "body.h"
// this one needs to handle:
// - BodyVerticiesBuffer
// - BodyTransformBuffer


struct BufferSectionProperties {
  size_t start;
  size_t size;
};
struct BodyBuffersSectionProperties {
  BufferSectionProperties vbo_details;
  BufferSectionProperties ebo_details;
  BufferSectionProperties ibo_details;
  BufferSectionProperties ssbo_details;
};

struct ShaderStorageBufferData {
  glm::mat4 obj_transform;
  glm::vec4 obj_color;
};
class BodiesRenderer {
  private:
    ArrayBuffer<float> vbo = ArrayBuffer<float>(); // for object base vertices
    ElementBuffer ebo = ElementBuffer(); // in what order to draw vertices
    
    VertexArray<float> vao = VertexArray(ebo, vbo);
    
    DrawIndirectBuffer ibo = DrawIndirectBuffer(); // gl_DrawId for each object (set of indices)
    ShaderStorageBuffer<ShaderStorageBufferData> ssbo = ShaderStorageBuffer<ShaderStorageBufferData>(0); // for object transform, rotation
    
    
    std::unordered_map<Body*, BodyBuffersSectionProperties> bodies;
  public:
    BodiesRenderer(){
      // fix all of these hardcoded stuff
      vao.setVetrexAttribPointer(GL_FLOAT, 0, 3, 3 * sizeof(float), 0); 
    }

    // should add a already exists check
    void addBody(Body* body);

    void updateBodyTransform(Body* body);

    void draw(){
      vao.bind();
      vbo.bind();
      ebo.bind();
      ibo.bind();
      ssbo.bind();
      glMultiDrawElementsIndirect(GL_TRIANGLES, GL_UNSIGNED_INT, 0, this->bodies.size(), sizeof(DrawElementsIndirectCommand));
    }



};