#ifndef SNAKE_H 
#define SNAKE_H

#include <iostream>
#include <glad/glad.h>
#include <glfw/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "direction.h"

#include "texture.h"

class fruit;
class Shader;
class game;


class snake
{
public: 

	Texture texture;

	glm::vec3 direction;
	DIRECTION enum_d;
	glm::vec3 future_direction;
	glm::vec3 position ;

	glm::vec3 up;
	glm::vec3 down;
	glm::vec3 right;
	glm::vec3 left;

	float speed;
	float time;
	bool moved;

	snake(Texture TEXTURE , float Speed = 3.0f);
	void changeDirection(DIRECTION d);
	void move(float dt, game GAME);
	void draw(Shader& shader);
	void eat_collisions(fruit &fruit);
	void delete_resources();

private:

	unsigned int VBO, VAO;
	std::vector<float> vertices;
	std::vector<glm::vec3> prev_positions;
	int size=10;
	float lasttime;
	void update_enum_d();
};

#endif
