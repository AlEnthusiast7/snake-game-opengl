#ifndef FRUIT_H
#define FRUIT_H

#include <glm/glm.hpp>
#include "texture.h"
#include "shader.h"

class fruit
{
public:
	Texture texture;
	glm::vec3 position;

	fruit(Texture TEXTURE);
	void draw(Shader &shader);
	void delete_resources();
	void changeLoc();

private:
	unsigned int VBO, VAO;
	std::vector<float> vertices; 
};

#endif
