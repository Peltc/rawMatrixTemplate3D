#include<glad/gl.h>
#include<stdlib.h>
#include"cube.h"
//cube.c
cube* _init_cube(){
	cube* c = malloc(sizeof(cube));
	c->r = 1.0f;
	c->posx = 0.0f;
	c->posy = 0.0f;
	c->sx = 0.0f;
	c->sy = 0.0f;
	float vertex[18] = 
	{
		c->r,c->r,c->r-c->r,
		-c->r,c->r,c->r-c->r,
		-c->r,-c->r,c->r-c->r,
		
		c->r,c->r,c->r-c->r,
		-c->r,-c->r,c->r-c->r,
		c->r,-c->r,c->r-c->r
	};
	glGenVertexArrays(1,&c->vao);
	glBindVertexArray(c->vao);
	glGenBuffers(1,&c->vbo);
	glBindBuffer(GL_ARRAY_BUFFER,c->vbo);
	glBufferData(GL_ARRAY_BUFFER,sizeof(vertex),vertex,GL_STATIC_DRAW);
	glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(float) * 3,(void*)0);
	glEnableVertexAttribArray(0);
	return c;
}
void _draw_cube(cube* c){
	glBindVertexArray(c->vao);
	glBindBuffer(GL_ARRAY_BUFFER,c->vbo);
	glDrawArrays(GL_TRIANGLES,0,6);
}
