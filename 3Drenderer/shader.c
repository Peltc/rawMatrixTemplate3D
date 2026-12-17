#include<glad/gl.h>
// shader.c
#include<stdlib.h>
#include<stdio.h>
#include"shader.h"
#include<stdbool.h>
char infologs[512];
int success;
shader* _init_shader(){
	shader* s = malloc(sizeof(shader));
	if(s==NULL){
		printf("Shader NULL!\n");
		return NULL;
	}
	const char* fmShader = 
		"#version 120\n"
		"void main(){\n"
		"	gl_FragColor = vec4(1.0,0.0,0.0,1.0);\n"
		"}\n";
	const char* vtShader = 
		"#version 120\n"
		"uniform mat4 m;\n"
		"uniform mat4 v;\n"
		"uniform mat4 p;\n"
		"attribute vec4 aMainPos;\n"
		"void main(){\n"
		"	vec4 mainmat = p * v * m * vec4(aMainPos.x,aMainPos.y,aMainPos.z,1.0);\n"
		"	gl_Position = mainmat;\n"
		"}\n";
	s->fmSource = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(s->fmSource,1,&fmShader,NULL);
	glCompileShader(s->fmSource);
	s->vtSource = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(s->vtSource,1,&vtShader,NULL);
	glCompileShader(s->vtSource);
	s->program = glCreateProgram();
	_checkfmshader(s);
	_checkvtshader(s);
	glAttachShader(s->program,s->fmSource);
	glAttachShader(s->program,s->vtSource);
	glLinkProgram(s->program);	
	s->pLoc = glGetUniformLocation(s->program,"p");
	s->vLoc = glGetUniformLocation(s->program,"v");
	s->mLoc = glGetUniformLocation(s->program,"m");
	return s;
}
void _checkfmshader(shader* s){
	glGetShaderiv(s->fmSource,GL_COMPILE_STATUS,&success);
	if(success==false){
		glGetShaderInfoLog(s->fmSource,512,NULL,infologs);
		printf("Error fragment: %s", infologs);
	}
}
void _checkvtshader(shader* s){
	glGetShaderiv(s->vtSource,GL_COMPILE_STATUS,&success);
	if(success==false){
		glGetShaderInfoLog(s->vtSource,512,NULL,infologs);
		printf("Error vertex: %s", infologs);
	}
}
void _useshader(shader* s){
	glUseProgram(s->program);
}










