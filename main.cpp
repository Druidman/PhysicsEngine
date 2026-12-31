#include "vendor/glad/glad.h"
#include <GLFW/glfw3.h>

#include <iostream>
#include <fstream>
#include <sys/types.h>


#include "vendor/glm/glm.hpp"
#include "vendor/glm/vec2.hpp"
#include "vendor/glm/gtc/matrix_transform.hpp"
#include "vendor/glm/gtc/type_ptr.hpp"

#include "buffers/arrayBuffer.h"
#include "buffers/elementBuffer.h"
#include "shaders/shaderProgram.h"
#include "bodies/bodiesRenderer.h"
#include "bodies/CubeBody.h"
#include "bodies/SphereBody.h"
#include "camera/camera.h"





void framebuffer_size_callback(GLFWwindow*, int width, int height)
{
  std::cout << "WIDTH: " << width << " HEIGHT: " << height << '\n';
  glViewport(0, 0, width, height );
}  

void processInput(GLFWwindow *window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}


int main(){
  
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
  
  GLFWwindow* window = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);
  if (window == NULL)
  {
    std::cout << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);

  if (!gladLoadGL(glfwGetProcAddress))
  {
      std::cout << "Failed to initialize GLAD" << std::endl;
      return -1;
  }    

  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);  
  
  {

    BodiesRenderer bodiesRenderer = BodiesRenderer();
    SphereBody body = SphereBody({glm::vec3(0,0,0),glm::vec3(0,0,0)}, glm::vec4(1.0f,0.0f,0.0f,0.0f), 0.75);

    CubeBody body2 = CubeBody({glm::vec3(0,0,0),glm::vec3(0,0,0)}, glm::vec4(0.0f,1.0f,0.0f,0.0f), 1);

    bodiesRenderer.addBody(&body);
    bodiesRenderer.addBody(&body2);

    Camera camera = Camera(glm::vec3(3.0f, 0.0f, 0.0f));

    camera.setTarget(glm::vec3(0.0f, 0.0f, 0.0f));
    
    // SHADERS
    ShaderProgram shaderProgram("shaders/vertex.glsl", "shaders/fragment.glsl");
    

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    GLint viewLoc = shaderProgram.getUniformLocation("view");
    GLint projLoc = shaderProgram.getUniformLocation("projection");
    
    double lastTime = glfwGetTime();
    double currentTime = glfwGetTime();
    double delta = lastTime - currentTime;

    while(!glfwWindowShouldClose(window))
    {
      currentTime = glfwGetTime();
      delta = currentTime - lastTime;
      lastTime = currentTime;

      std::cout << "FPS: " << (1 / delta) << '\n';
      body2.rotateBy(glm::vec3(glm::radians(20*delta), glm::radians(20*delta), 0));
      body.rotateBy(glm::vec3(glm::radians(-20*delta), 0, glm::radians(20*delta)));
      // rendering
      processInput(window);
  
      glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT);

      // drawing using first vao
      // shaders
      shaderProgram.use();
      
      glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(camera.getView()));

      int width, height;
      glfwGetFramebufferSize(window, &width, &height);
      if (height > 0) { 
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(camera.getProjection((float)width / height)));
      }

      bodiesRenderer.draw();

      glfwSwapBuffers(window);
      glfwPollEvents();    
    }
  }
  glfwTerminate();
  std::cout << "Window closed...\n";
  
  return 0;
}
