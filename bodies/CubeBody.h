#pragma once
#include "./body.h"


class CubeBody : public Body {
  private:
    float width;

  public:
    CubeBody(BodyTransform transform, glm::vec4 color, float width) : Body(transform, color), width(width){
      init();
    }

  protected:
    virtual void generateBaseVertices() override {
      const float h = width / 2.0f;
      this->vertices = {
        // front face (+z)
        -h,  h,  h, //0 top left
         h,  h,  h, //1 top right
        -h, -h,  h, //2 bottom left
         h, -h,  h, //3 bottom right
        // back face (-z)
        -h,  h, -h, //4 top left
         h,  h, -h, //5 top right
        -h, -h, -h, //6 bottom left
         h, -h, -h  //7 bottom right
      };
    };
    virtual void generateBaseIndices() override {
      // counter-clockwise when viewed from outside the cube
      this->indices = {
        2,3,1,  2,1,0, // front
        7,6,4,  7,4,5, // back
        6,2,0,  6,0,4, // left
        3,7,5,  3,5,1, // right
        0,1,5,  0,5,4, // top
        6,7,3,  6,3,2  // bottom
      };
    };
};
