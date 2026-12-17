#include<stdlib.h>
#include<stdio.h>
#include"matrix.h"
#include<math.h>
matrix* _identity(){
	matrix* m = malloc(sizeof(matrix));
	m->matt[0] = 1.0f; m->matt[1] = 0.0f; m->matt[2] = 0.0f; m->matt[3] = 0.0f;
	m->matt[4] = 0.0f; m->matt[5] = 1.0f; m->matt[6] = 0.0f; m->matt[7] = 0.0f;
	m->matt[8] = 0.0f; m->matt[9] = 0.0f; m->matt[10] = 1.0f; m->matt[11] = 0.0f;
	m->matt[12] = 0.0f; m->matt[13] = 0.0f; m->matt[14] = 0.0f; m->matt[15] = 1.0f;
	return m;
}
matrix* translation(float tx,float ty,float tz){
	matrix* m = _identity();
	if(m==NULL){
		printf("Error from matrix translation!\n");
		return NULL;
	}
	m->matt[3] = tx;
	m->matt[7] = ty;
	m->matt[11] = tz;
	return m;

}
matrix* scale(float sx,float sy,float sz){
	matrix* m = _identity();
	if(m==NULL){
		printf("Error from matrix scale!\n");
		return NULL;
	}
	m->matt[0] = sx;
	m->matt[5] = sy;
	m->matt[10] = sz;
	return m;
}
matrix* rotate_x(float angleX){
	matrix* m = _identity();
	m->matt[5] = cosf(angleX); m->matt[6] = -sinf(angleX);
	m->matt[9] = sinf(angleX); m->matt[10] = cosf(angleX);
	return m;
}
matrix* rotate_y(float angleY){
	matrix* m = _identity();
	m->matt[0] = cosf(angleY); m->matt[2] = sinf(angleY);
	m->matt[8] = -sinf(angleY);m->matt[10] = cosf(angleY);
	return m;
}
matrix* rotate_z(float angleZ){
	matrix* m = _identity();
	m->matt[0] = cosf(angleZ); m->matt[1] = -sinf(angleZ);
	m->matt[4] = sinf(angleZ); m->matt[5] = cosf(angleZ);
	return m;
}

// I don't know this motherufcker
matrix* perspective(float fov,float near,float far){
	matrix* m = _identity();
	float aspect = (1280.0f / 720.0f);
	float f = (1.0f / tanf(fov * 0.5f));
	float nf = (1.0f / (near - far));
	m->matt[0] = f/aspect; 
	m->matt[5] = f;
	m->matt[10] = (far + near) * nf;
	m->matt[11] = (2 * far * near * nf);
	m->matt[14] = -1;
	return m;
}

// this is the matrix multiplication
matrix* multiplication(matrix* a, matrix* b){
	if(a==NULL||b==NULL){
			printf("a is NULL!\n");
			return NULL;
	}
	matrix* m  = malloc(sizeof(matrix));
	if(m==NULL){
		printf("NULL m from multiplacation shit\n");
		return NULL;
	}
	for(int c = 0; c < 4; c++){
		for(int r = 0; r < 4; r++){
			m->matt[r * 4 + c] = 
				a->matt[r * 4 + 0] * b->matt[0 * 4 + c] + 
				a->matt[r * 4 + 1] * b->matt[1 * 4 + c] +
				a->matt[r * 4 + 2] * b->matt[2 * 4 + c] +
				a->matt[r * 4 + 3] * b->matt[3 * 4 + c];
		}
	}
	return m;
}
















