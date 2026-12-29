#pragma once
#include "./body.h"


class SphereBody : public Body {
  private:
    float radius;

  public:
    SphereBody(glm::vec3 position, float radius) : radius(radius), Body(position){
      init();
    }

  protected:
    virtual void generateBaseVertices() override {this->vertices = {};};
    virtual void generateBaseIndices() override {this->indices = {};};
};