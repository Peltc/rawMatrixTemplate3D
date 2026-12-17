#pragma once
#include<glad/gl.h>
typedef struct {
	GLuint vao;
	GLuint vbo;
	float r;
	float posx;
	float posy;
	float sx;
	float sy;


} cube;
cube* _init_cube();
void _draw_cube(cube* c);



