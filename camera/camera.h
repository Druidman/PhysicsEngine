#pragma once
#include "../vendor/glm/glm.hpp"
#include "../vendor/glm/gtc/matrix_transform.hpp"

class Camera {
  private:
    glm::vec3 position;
    glm::vec3 target = glm::vec3(0.0f, 0.0f, 0.0f);

  
    static constexpr glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);

  public:
    Camera(glm::vec3 position) : position(position) {}

    
    glm::mat4 getView() const {
      return glm::lookAt(position, target, worldUp);
    }

    glm::mat4 getProjection(float aspect) const {
      return glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
    }

    void setPosition(glm::vec3 position){
      this->position = position;
    }

    void setTarget(glm::vec3 target){
      this->target = target;
    }
};
