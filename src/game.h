#include "shader.h"
#include <vector>
#include "snake.h"
#include "direction.h"

class Camera;

#ifndef GAME_H
#define GAME_H

class game {
public:
  int scr_w;
  int scr_h;

  std::vector<float> horizontal_points;
  std::vector<float> vertical_points;

  int size[2];
  Shader shader;

  unsigned int VBO;
  unsigned int VAO;

  unsigned int VBO2;
  unsigned int VAO2;

  game(int w = 800, int h = 600, int s1 = 30, int s2 = 30);
  void draw(Camera &cam);
  float getNearest(glm::vec3 position, DIRECTION current_d);
};

#endif
