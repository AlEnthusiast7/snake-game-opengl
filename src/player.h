#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <glad/glad.h>
#include <glfw/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "texture.h"
#include "shader.h"

class player
{
public: 
	enum DIRECTION
	{
		PLAYER_UP,
		PLAYER_LEFT, 
		PLAYER_DOWN,
		PLAYER_RIGHT
	};

	glm::vec3 direction = glm::vec3(-1.0f,0.0f,0.0f);
	glm::vec3 position = glm::vec3(0.0f,0.0f,0.0f);
	Texture texture;
	float speed = 3.0f;

	player(Texture TEXTURE , float Speed = 3.0f);
	void changeDirection(DIRECTION d);
	void move(float dt);
	void draw(Shader shader);
private:

	unsigned int VBO, VAO;
	std::vector<float> vertices;
	std::vector<glm::vec3> prev_positions;
};

#endif
