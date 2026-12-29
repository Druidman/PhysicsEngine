#include "./bodiesRenderer.h"
#include "./body.h"

void BodiesRenderer::updateBodyTransform(Body* body){
  // updating body transform means updating ssbo. 
 
  if (!this->bodies.count(body)){
    std::cout << "Attempting to update body transform while not added to the renderer\n";
  };
  
  this->ssbo.updateData(this->bodies[body].ssbo_details.start, body->getTransformMatrix());
}

void BodiesRenderer::addBody(Body* body){
  
  if (this->bodies.count(body)){
    std::cout << "Attempting to add body to the renderer AGAIN\n";
  };

  

  // ADD BASE BODY ITSELF - WHY SEPERATE FOR EACH? BECAUSE IN FUTURE EACH BODY WILL BE DIFFERENT
  const std::vector<float> &vertices = body->getVertices();
  const std::vector<uint> &indices = body->getIndices();
  const glm::mat4 &transform = body->getTransformMatrix();

  size_t vbo_section_start = vbo.appendData(vertices);
  size_t ebo_section_start = ebo.appendData(indices);


  // ADD BODY PROPERTIES TO SSBO
  
  DrawElementsIndirectCommand cmd = {
    // (uint)indices.size(),
    6,
    1,
    // using current size we mark the end of current
    (uint)(ebo_section_start / sizeof(uint)),
    (int)(vbo_section_start / (sizeof(float) * 3)),
    // (uint)(this->bodies.size() * 6),
    // (int)(this->bodies.size() * 4),
    0
  };

  size_t ibo_section_start = ibo.appendData(cmd);
  size_t ssbo_section_start = ssbo.appendData(transform);

  BodyBuffersSectionProperties sections = {
     {vbo_section_start, vertices.size() * sizeof(float)},
     {ebo_section_start, indices.size() * sizeof(uint)},
     {ibo_section_start, sizeof(DrawElementsIndirectCommand)},
     {ssbo_section_start, sizeof(transform)}
    };
    std::cout << vbo_section_start << ' ' << ebo_section_start << ' ' << ibo_section_start << ' ' << ssbo_section_start << ' '<< '\n';
  this->bodies.insert({
    body, 
    sections
  });

  body->assignRenderer(this);
}