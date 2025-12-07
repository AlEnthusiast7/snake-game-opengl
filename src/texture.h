#ifndef TEXTURE_H
#define TEXTURE_H

#include <iostream>
#include <string>

#include "stb_image.h"
#include <glad/glad.h>


class Texture
{
public:
	unsigned int ID;
	Texture(std::string path, bool png); 
	void use(int slot);
};
#endif
