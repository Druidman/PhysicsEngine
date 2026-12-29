
#pragma once
#include "../vendor/glm/glm.hpp"
#include "../vendor/glm/gtc/matrix_transform.hpp"

class BodiesRenderer;

struct BodyTransform {
  glm::vec3 position;
  glm::vec3 rotation;
};

class Body{
  // currently only rectangular bodies

  private:
    const float width, height;

    BodyTransform transform;


    BodiesRenderer* renderer;

    // vertices
    // 4 vertices
    std::vector<float> vertices;
    std::vector<uint> indices = {
      0,3,2, // first triangle
      0,1,3  // second triangle
    };
    
    
    
  public:
    Body(glm::vec3 position, float width, float height) : width(width), height(height) {
      transform.position = position;
      transform.rotation = glm::vec3(0.0f,0.0f,0.0f);
      this->vertices = generateBaseVertices();
      
    }

    inline void assignRenderer(BodiesRenderer* p_renderer){
      this->renderer = p_renderer;
    }

    // const ref prevents accidental modification
    
    inline const std::vector<float>& getVertices(){
      return this->vertices;
    }

    inline const std::vector<uint>& getIndices(){
      return this->indices;
    }

    inline const BodyTransform& getTransform(){
      return this->transform;
    }
    inline const glm::mat4 getTransformMatrix(){
      glm::mat4 m(1.0f);
      m = glm::translate(m, this->transform.position);
      m = glm::rotate(m, this->transform.rotation.x, glm::vec3(1,0,0));
      m = glm::rotate(m, this->transform.rotation.y, glm::vec3(0,1,0));
      m = glm::rotate(m, this->transform.rotation.z, glm::vec3(0,0,1));

      return m;
    }


    // transform

    inline void moveBy(glm::vec3 delta){
      this->transform.position += delta;
      updateRendererTransformState();
    }
    inline void moveTo(glm::vec3 position){
      this->transform.position = position;
      updateRendererTransformState();
    }

    inline void rotateBy(glm::vec3 rotation){
      this->transform.rotation += rotation;
      updateRendererTransformState();
    }
    inline void rotateTo(glm::vec3 rotation){
      this->transform.rotation = rotation;
      updateRendererTransformState();
    }
  
  private:
    std::vector<float> generateBaseVertices();
    void updateRendererTransformState();
    
};