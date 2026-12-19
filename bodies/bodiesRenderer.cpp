#include "./bodiesRenderer.h"


void BodiesRenderer::addBody(Body* body){
  
  // yea ik everything is hardcoded


  // ADD BASE BODY ITSELF - WHY SEPERATE FOR EACH? BECAUSE IN FUTURE EACH BODY WILL BE DIFFERENT
  std::array<float, 12>& vertices = body->getVertices();
  std::array<uint, 6>& indices = body->getIndices();
  vbo.appendData(vertices);
  ebo.appendData(indices);


  // ADD BODY PROPERTIES TO SSBO
  DrawElementsIndirectCommand cmd = {
    6,
    1,
    this->bodies.size() * 6,
    0,
    0
  };
  ibo.appendData(cmd);

  ssbo.appendData(body->getPosition());

  this->bodies.push_back(body);
}