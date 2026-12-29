#pragma once
#include "./body.h"


class CubeBody : public Body {
  private:
    float width;

  public:
    CubeBody(glm::vec3 position, float width) : Body(position), width(width){
      init();
    }

  protected:
    virtual void generateBaseVertices() override {
      glm::vec2 topLeft = glm::vec2(-width/2.0f, width/2.0f);
      glm::vec2 topRight = glm::vec2(width/2.0f, width/2.0f);
      glm::vec2 bottomLeft = glm::vec2(-width/2.0f, -width/2.0f);
      glm::vec2 bottomRight = glm::vec2(width/2.0f, -width/2.0f);
      this->vertices = {
        // no color info no nothin duuuh
        topLeft[0], topLeft[1], 0.0f, //0
        topRight[0], topRight[1], 0.0f, //1
        bottomLeft[0], bottomLeft[1], 0.0f, //2
        bottomRight[0], bottomRight[1], 0.0f //3
      };
    };
    virtual void generateBaseIndices() override {
      this->indices = {
      0,3,2, // first triangle
      0,1,3  // second triangle
    };};
};