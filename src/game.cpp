#include "game.h"
#include "camera.h"



game::game(int w, int h, int s1, int s2): scr_w(w), scr_h(h), shader(Shader("shaders/grid_vs.glsl","shaders/grid_fs.glsl"))
{
	size[0] =s1;
	size[1] =s2;

	float world_width = 16.0f;
	float world_height = 12.0f;

	for (int i=0; i<size[0]+1;i++)
	{
		float current_x = -world_width/2.0f + (world_width/(float)size[0] * (float)i);
		float bottom_z = -world_height/2;
		float top_z = world_height/2;

		horizontal_points.push_back(current_x);
		horizontal_points.push_back(top_z);
		horizontal_points.push_back(current_x);
		horizontal_points.push_back(bottom_z);
	}

	for (int j=0; j<size[1]+1;j++)
	{
		float current_z = -world_height/2.0f + (world_height/(float)size[1]*(float)j);
		float right_x = world_width/2;
		float left_x = -world_width/2;

		vertical_points.push_back(left_x);
		vertical_points.push_back(current_z);
		vertical_points.push_back(right_x);
		vertical_points.push_back(current_z);
	}

	//HORIZONTAL LINES
	glGenBuffers(1, &VBO);
	glGenVertexArrays(1, &VAO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, horizontal_points.size()*sizeof(float), horizontal_points.data(), GL_STATIC_DRAW);
	
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2*sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	// VERTICAL LINES
	glGenBuffers(1, &VBO2);
	glGenVertexArrays(1, &VAO2);

	glBindVertexArray(VAO2);

	glBindBuffer(GL_ARRAY_BUFFER, VBO2);
	glBufferData(GL_ARRAY_BUFFER, vertical_points.size()*sizeof(float), vertical_points.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0,2,GL_FLOAT, GL_FALSE, 2*sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);


	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

};

void game::draw(Camera& cam)
{
	shader.use();
	
	glm::mat4 model = glm::mat4(1.0f);
	shader.setMat("model", model);

	glm::mat4 view = cam.GetViewMatrix(true);
	shader.setMat("view", view);

	glm::mat4 projection = glm::perspective(glm::radians(cam.Zoom), 800.0f/600.0f, 1.0f, 100.0f);
	shader.setMat("projection", projection);

	glBindVertexArray(VAO);
	glDrawArrays(GL_LINES, 0, horizontal_points.size()/2);

	glBindVertexArray(VAO2);
	glDrawArrays(GL_LINES, 0, vertical_points.size()/2);
}

float game::getNearest(glm::vec3 position, DIRECTION current_d)
{
	if (current_d == snake_RIGHT || current_d == snake_LEFT)
	{
		bool d = (current_d == snake_RIGHT);

		for (int i=0; i<horizontal_points.size(); i+=4)
		{
			if (horizontal_points[i] < position.x && position.x < horizontal_points[i+4])
			{
				if (d)
					return horizontal_points[i+4];
				return horizontal_points[i+4];
			} 
		}
	}
	
	if (current_d == snake_DOWN || current_d == snake_UP)
	{
		bool d = (current_d == snake_DOWN);

		for (int i=1; i<vertical_points.size(); i+=4)
		{
			if (vertical_points[i] < position.z && position.z < vertical_points[i+4])
			{
				if (d)
					return vertical_points[i+4];
				return vertical_points[i+4];
			} 
		}
	}

	return 9999.0f;


}
