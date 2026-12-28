#include "./bodiesRenderer.h"
#include <span>

void BodiesRenderer::addBody(Body &body){
  
  // yea ik everything is hardcoded

  // ADD BASE BODY ITSELF - WHY SEPERATE FOR EACH? BECAUSE IN FUTURE EACH BODY WILL BE DIFFERENT
  vbo.appendData(body.getVertices());
  ebo.appendData(body.getIndices());


  // ADD BODY PROPERTIES TO SSBO
  DrawElementsIndirectCommand cmd = {
    6,
    1,
    // using current size we mark the end of current
    (uint)(this->bodies.size() * 6),
    (int)(this->bodies.size() * 4),
    0
  };

  ibo.appendData(cmd);
  ssbo.appendData(body.getTransform());

  this->bodies.push_back(&body);
}