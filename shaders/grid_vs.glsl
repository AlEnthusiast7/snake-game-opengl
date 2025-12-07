#version 460 core

layout(location=0) in vec2 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec4 gl_Position;

void main()
{
	gl_Position = projection*view*model*vec4(aPos.x, 0.0f, aPos.y, 1.0f);
}
