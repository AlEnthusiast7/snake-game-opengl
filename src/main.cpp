#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "camera.h"
#include "fruit.h"
#include "shader.h"
#include "snake.h"
#include "texture.h"
#include "game.h"

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void processInput(GLFWwindow *window, snake &PLAYER);

int scr_w = 800;
int scr_h = 600;

float dt = 0.0f;
float lastframe = 0.0f;

int main() {
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow *window = glfwCreateWindow(scr_w, scr_h, "Snake", NULL, NULL);
  if (window == NULL) {
    std::cout << "FAILED TO CREATE GLFW WINDOW" << std::endl;
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  glEnable(GL_DEPTH_TEST);

  const char *vertexShaderPATH =
      "shaders/vertex_shader.glsl";
  const char *fragmentShaderPATH =
      "shaders/fragment_shader.glsl";
  Shader shader = Shader(vertexShaderPATH, fragmentShaderPATH);

  Texture container_texture = Texture(
      "assets/container.jpg", false);
  Texture face_texture = Texture(
      "assets/awesomeface.png", true);

  Camera camera = Camera();
  snake PLAYER = snake(face_texture);
  game GAME = game();
  fruit FRUIT = fruit(container_texture);


  shader.use();
  shader.setInt("texture1", 0);
  shader.setInt("texture2", 1);

  std::vector<fruit> fruits = {};

  while (!glfwWindowShouldClose(window)) {
    dt = glfwGetTime() - lastframe;
    lastframe = glfwGetTime();

    processInput(window, PLAYER);

    glClearColor(0.2f, 0.5f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    GAME.draw(camera);

    shader.use();

    glm::mat4 view = camera.GetViewMatrix(true);
    shader.setMat("view", view);

    glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), 800.0f/600.0f, 1.0f, 100.0f);
    shader.setMat("projection", projection);

    FRUIT.draw(shader);

    PLAYER.move(dt, GAME);
    PLAYER.draw(shader);
    PLAYER.eat_collisions(FRUIT);

    std::cout << "Position:" << PLAYER.position.x << " , " <<  PLAYER.position.z << " Frames per second " << 1/dt << std::endl;

    glfwPollEvents();
    glfwSwapBuffers(window);
  }

  PLAYER.delete_resources();
  FRUIT.delete_resources();

  glfwTerminate();
  return 0;
}
void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
  glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window, snake &PLAYER) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);

  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS ||glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
    PLAYER.changeDirection(snake_UP);
  if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS ||glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
    PLAYER.changeDirection(snake_LEFT);
  if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS ||glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
    PLAYER.changeDirection(snake_DOWN);
  if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS||glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
    PLAYER.changeDirection(snake_RIGHT);
}
