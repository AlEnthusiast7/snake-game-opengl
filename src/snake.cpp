#include "snake.h"
#include "game.h"
#include "fruit.h"
#include "shader.h"

snake::snake(Texture TEXTURE , float Speed): 
	texture(TEXTURE), 
	speed(Speed),
	direction(glm::vec3(-1.0f,0.0f,0.0f)),
	future_direction(direction),
	enum_d(snake_LEFT),
	position(glm::vec3(0.0f,0.0f,0.0f)),
	up(glm::vec3(0.0f,0.0f,-1.0f)),
	down(glm::vec3(0.0f,0.0f,1.0f)),
	right(glm::vec3(1.0f,0.0f,0.0f)),
        left(glm::vec3(-1.0f,0.0f,0.0f)),
	time(0.0f)
{


vertices = {
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f
};

	glGenBuffers(1, &VBO);
	glGenVertexArrays(1,&VAO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER,vertices.size()*sizeof(float), vertices.data(), GL_DYNAMIC_DRAW);

	glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,5*sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1,2, GL_FLOAT, GL_FALSE, 5*sizeof(float), (void*)(3*sizeof(float)));
	glEnableVertexAttribArray(1);

	for (int i=0; i<size;i++)
		prev_positions.push_back(glm::vec3(0.0f,0.0f,0.0f));

	
}
void snake::delete_resources()
{
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
}

void snake::changeDirection(DIRECTION d)
{
	switch (d){
		case (snake_UP):
			future_direction = up;
			direction = (direction == down)? up : direction; 
			break;
		case (snake_LEFT):
			future_direction = left;
			direction = (direction == right)? left: direction;
			break;
		case (snake_DOWN):
			future_direction = down;
			direction = (direction == up)? down: direction;
			break;
		case (snake_RIGHT):
			future_direction = right;
			direction = (direction == left)? right: direction;
			break;
		
	};
	update_enum_d();
}

void snake::move(float dt, game GAME)
{
	position += speed*dt*direction;

	position.x  = (position.x< -8.0f)? position.x+16.0f: position.x;
	position.x =  (position.x>8.0f)? position.x-16.0f: position.x;

	position.z = (position.z < -6.0f)? position.z+12.0f: position.z;
	position.z = (position.z >  6.0f)? position.z-12.0f: position.z;

	//check whether to change direction based on the grid
	if ( future_direction != direction)
	{
		float point = GAME.getNearest(position, enum_d);
		if (direction == right || direction == left)
		{
			if (abs(point-position.x) < 0.05)
				direction = future_direction;
		}
		if (direction == up || direction == down)
		{
			if (abs(position.z - point) <0.05)
				direction = future_direction;
		}

	}

	update_enum_d();

}

void snake::draw(Shader& shader)
{
	shader.use();
	texture.use(0);
	glBindVertexArray(VAO);

	glm::mat4 model = glm::mat4(1.0f);
	model = glm::translate(model, position);
	shader.setMat("model", model);	
	

	glDrawArrays(GL_TRIANGLES, 0, 36);
	
	if (glfwGetTime() - lasttime > 0.2f)
	{
		prev_positions.push_back(position);
		lasttime = glfwGetTime();
			
	}
	if (prev_positions.size() > size)
	{
		prev_positions.erase(prev_positions.begin());
	}

	for (int i=0; i<prev_positions.size();i++)
	{
		glm::mat4 model = glm::mat4(1.0f);
		model = glm::translate(model, prev_positions.at(i));
		shader.setMat("model", model);	
		glDrawArrays(GL_TRIANGLES, 0, 36);
	}

}

void snake::eat_collisions(fruit &fruit)
{
	if (sqrt( pow((position.x-fruit.position.x),2) + pow((position.z-fruit.position.z),2)) < 0.5f)
	{
		fruit.changeLoc();
		size++;
	}
	



}

void snake::update_enum_d()
{
	if (direction ==up)
		enum_d = snake_UP;
	if(direction==down)
		enum_d = snake_DOWN;
	if (direction==right)
		enum_d = snake_RIGHT;
	if (direction==left)
		enum_d = snake_LEFT;
}




