
#pragma once
#include "../vendor/glm/glm.hpp"
#include "../vendor/glm/gtc/matrix_transform.hpp"

class BodiesRenderer;

struct BodyTransform {
  glm::vec3 position;
  glm::vec3 rotation;
};

class Body{
  protected:
    BodyTransform transform;
    glm::vec4 color;

    BodiesRenderer* renderer = nullptr;

    std::vector<float> vertices;
    std::vector<uint> indices;
    
    
    
  protected:
    Body(BodyTransform transform, glm::vec4 color) : transform(transform), color(color){}

    void init(){
      generateBaseVertices();
      generateBaseIndices();
    }

    virtual void generateBaseVertices() = 0;
    virtual void generateBaseIndices() = 0;

  public:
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
    inline const glm::vec4 getColor(){
      return this->color;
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
    void updateRendererTransformState();
    
};