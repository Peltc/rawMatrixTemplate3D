#pragma once
#include<stdlib.h>
#include<stdio.h>
typedef struct {
	float matt[16];	
	

} matrix;
matrix* _identity();
matrix* translation(float tx,float ty,float tz);
matrix* scale(float sx,float sy,float sz);
matrix* rotate_x(float angleX);
matrix* rotate_y(float angleY);
matrix* rotate_z(float angleZ);
matrix* perspective(float fov,float near,float far);
matrix* multiplication(matrix* a, matrix* b);








