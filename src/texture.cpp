#include "texture.h"

Texture::Texture(std::string path, bool png){
	glGenTextures(1, &ID);
	glBindTexture(GL_TEXTURE_2D, ID);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

	stbi_set_flip_vertically_on_load(true);

	int width, height, channels;
	unsigned char *data = stbi_load(path.c_str(), &width, &height, &channels, 0);
	if (data) 
	{
		if (png) 
		{
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		} else
		{
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		}

		glGenerateMipmap(GL_TEXTURE_2D);
	} else 
	{
		std::cout << "Failed to load texture with path: " << path << std::endl;
	}
	stbi_image_free(data);
}

void Texture::use(int slot)
{
	switch (slot){
		case 0:
			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, ID);
			break;
		case 1:
			glActiveTexture(GL_TEXTURE1);
			glBindTexture(GL_TEXTURE_2D, ID);
			break;
		case 2:
			glActiveTexture(GL_TEXTURE2);
			glBindTexture(GL_TEXTURE_2D, ID);
			break;
		case 3:
			glActiveTexture(GL_TEXTURE3);
			glBindTexture(GL_TEXTURE_2D, ID);
			break;
		case 4:
			glActiveTexture(GL_TEXTURE4);
			glBindTexture(GL_TEXTURE_2D, ID);
			break;
		case 5:
			glActiveTexture(GL_TEXTURE5);
			glBindTexture(GL_TEXTURE_2D, ID);
			break;
		case 6:
			glActiveTexture(GL_TEXTURE6);
			glBindTexture(GL_TEXTURE_2D, ID);
			break;
		case 7:
			glActiveTexture(GL_TEXTURE7);
			glBindTexture(GL_TEXTURE_2D, ID);
			break;
		case 8:
			glActiveTexture(GL_TEXTURE8);
			glBindTexture(GL_TEXTURE_2D, ID);
			break;
		case 9:
			glActiveTexture(GL_TEXTURE9);
			glBindTexture(GL_TEXTURE_2D, ID);
			break;
		case 10:
			glActiveTexture(GL_TEXTURE10);
			glBindTexture(GL_TEXTURE_2D, ID);
			break;
		case 11:
			glActiveTexture(GL_TEXTURE11);
			glBindTexture(GL_TEXTURE_2D, ID);
			break;
		case 12:
			glActiveTexture(GL_TEXTURE12);
			glBindTexture(GL_TEXTURE_2D, ID);
			break;
		case 13:
			glActiveTexture(GL_TEXTURE13);
			glBindTexture(GL_TEXTURE_2D, ID);
			break;
	};
	
}
