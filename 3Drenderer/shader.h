#pragma once
#include<glad/gl.h>


typedef struct {
	GLuint fmSource;
	GLuint vtSource;
	GLuint program;

	int pLoc;
	int vLoc;
	int mLoc;
} shader;
shader* _init_shader();
void _checkfmshader(shader* s);
void _checkvtshader(shader* s);
void _useshader(shader* s);



