
#pragma once
#include "../vendor/glm/glm.hpp"
#include "../vendor/glm/vec2.hpp"


struct BodyTransform {
  glm::vec2 position;
  float rotationRad;
};

class Body{
  // currently only rectangular bodies

  private:
    const float width, height;

    BodyTransform transform;

    // vertices
    // 4 vertices
    std::array<float, 12> vertices;
    std::array<uint, 6> indices = {
      0,3,2, // first triangle
      0,1,3  // second triangle
    };
    
    
    
  public:
    Body(glm::vec2 position, float width, float height) : height(height), width(width) {
      transform.position = position;
      transform.rotationRad = 0;
      this->vertices = generateBaseVertices();
      
    }
    
    inline std::array<float, 12>& getVertices(){
      return this->vertices;
    }

    inline std::array<uint, 6>& getIndices(){
      return this->indices;
    }

    inline BodyTransform getTransform(){
      return this->transform;
    }


    // transform

    inline void moveBy(glm::vec2 delta){
      this->transform.position += delta;
    }
    inline void moveTo(glm::vec2 position){
      this->transform.position = position;
    }

    inline void rotateBy(float angleRad){
      this->transform.rotationRad += angleRad;
    }
    inline void rotateTo(float angleRad){
      this->transform.rotationRad = angleRad;
    }
  
    private:
      std::array<float, 12> generateBaseVertices();
    
};