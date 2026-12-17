#include<glad/gl.h>
#include<GLFW/glfw3.h>
#include<math.h>
#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
//other OOP stuff
//main.c
#include"shader.h"
#include"cube.h"
#include"matrix.h"
// this project is only available for linux arch x86_64 

#define width 800
#define height 600
GLFWwindow* window;
GLFWmonitor* monitor;
const GLFWvidmode* mode;
bool running = true;
float rot_test = 0.0f;
void _3Dworld(shader* s){
	rot_test += 0.0003f;
	float fov_rad = (75.0f * M_PI / 180.0f);	
	//this is part is for obj model like rotation and other stuff like scale and translations ( i have to put matrix math for cube.c so that thing has his own coordinate properties)
	matrix* t = translation(0.0f,0.0f,0.0f);
	matrix* rx = rotate_x(rot_test);
	matrix* ry = rotate_y(0.0f);
	matrix* rz = rotate_z(0.0f);
	matrix* size = scale(0.7f,0.7f, 0.7f); // cube is just a triangle so i have to put 0.0f
	
	matrix* rot_xy = multiplication(rx, ry);
	matrix* R = multiplication(rz, rot_xy); // wtf is this what is the meaning of the R here? rotation model Z? hwats the purpose of this motherfuceekr
	matrix* r_s = multiplication(R, size); //rotation scale?
	
	// this one is camera looks like camera distance, far, fov, near stuff, and the projection where obj becoome smaller in distance
	matrix* model = multiplication(t, r_s);
	matrix* view = translation(0.0f,0.0f,-3.0f);
	matrix* proj = perspective(fov_rad,0.1f,100.0f);
	
	if(model != NULL && view != NULL && proj != NULL){
		glUniformMatrix4fv(s->mLoc,1,GL_TRUE,model->matt); //   putting them in gpu shit
		glUniformMatrix4fv(s->vLoc,1,GL_TRUE,view->matt);
		glUniformMatrix4fv(s->pLoc,1,GL_TRUE,proj->matt);
	}
	free(t);
	free(rx); // memory lick free trash cans
	free(ry);
	free(rz);
	free(size);
	free(rot_xy);
	free(R);
	free(r_s);
	free(model);
	free(view);
	free(proj);
}
// window stuff for arch
void _Window(){
	glfwInit();
	window = glfwCreateWindow(width,height,"3Drenderer",NULL,NULL);
	glfwMakeContextCurrent(window);
	gladLoadGL(glfwGetProcAddress);
	glfwSwapInterval(0);
	shader* mainshader = _init_shader();
	cube* maincube = _init_cube();
	while(running){
		glfwPollEvents();
		glDisable(GL_CULL_FACE);
		glClear(GL_COLOR_BUFFER_BIT);
		glClearColor(0.0f,0.0f,0.0f,1.0f);
		_useshader(mainshader);
		_3Dworld(mainshader);
		_draw_cube(maincube);
		glfwSwapBuffers(window);
		if(glfwWindowShouldClose(window)||glfwGetKey(window,GLFW_KEY_ESCAPE)==GLFW_PRESS){
			printf("Program Exit!\n");
			exit(0);
		}
	}
	glfwTerminate();
}
int main(int args, char* argv[]){
	_Window();
	return 0;
}
