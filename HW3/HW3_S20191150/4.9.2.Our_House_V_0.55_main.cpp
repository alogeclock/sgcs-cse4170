#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <GL/glew.h>
#include <GL/freeglut.h>
#include "Shaders/LoadShaders.h"
#include "Scene_Definitions.h"

Scene scene;

int ci = 0; // camera index
int mouse_move = 0; // 1 if mouse is moving, 0 otherwise

void display(void) {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	for (auto camera = scene.camera_list.begin(); camera != scene.camera_list.end(); camera++) {
		if (camera->get().flag_valid == false) continue;
		glViewport(camera->get().view_port.x, camera->get().view_port.y,
			camera->get().view_port.w, camera->get().view_port.h);
		scene.ViewMatrix = camera->get().ViewMatrix;
		scene.ProjectionMatrix = camera->get().ProjectionMatrix;
		scene.draw_world();
	}
	glutSwapBuffers();
}

#define CAM_TSPEED 1.5f
#define CAM_RSPEED 0.02f // rotation speed of camera
#define CTRL_W 23
#define CTRL_S 19
#define SPACE 32

void keyboard(unsigned char key, int x, int y) {
	static int flag_cull_face = 0, polygon_fill_on = 0, depth_test_on = 0;;
	Camera& cam = scene.camera_list[ci].get();
	Camera_View& cv = cam.cam_view;
	glm::mat3 RollRotationMatrix;
	glm::vec3 eye, target, up;
	float roll_angle;

	int nci = (ci + 1) % 5; // next camera index
	Camera &new_cam = scene.camera_list[nci].get();
	Camera_View &new_cv = new_cam.cam_view;

	// toggle axis, main camera is not visible, so doesn't contain it toggle key
	if (key >= '1' && key <= '8') {
		scene.camera_list[key - '1'].get().flag_axis = 1 - scene.camera_list[key - '1'].get().flag_axis;
		return;
	}

	switch (key) {
	case 27: // ESC key
		glutLeaveMainLoop(); // Incur destuction callback for cleanups.
		break;
	case 't': // toggle camera index (hard-coded)
		ci = nci;
		cam.flag_valid = false;
		fprintf(stdout, "^^^ Camera index changed to %d.\n", ci);
		new_cam.flag_valid = true;
		new_cam.ViewMatrix = glm::lookAt(new_cv.pos, new_cv.pos - new_cv.naxis, new_cv.vaxis);
		new_cam.ProjectionMatrix = glm::perspective(new_cam.cam_proj.params.pers.fovy, new_cam.cam_proj.params.pers.aspect, new_cam.cam_proj.params.pers.n, new_cam.cam_proj.params.pers.f);
		glutPostRedisplay();
		break;
	case 'c':
		flag_cull_face = (flag_cull_face + 1) % 3;
		switch (flag_cull_face) {
		case 0:
			glDisable(GL_CULL_FACE);
			glutPostRedisplay();
			fprintf(stdout, "^^^ No faces are culled.\n");
			break;
		case 1: // cull back faces;
			glCullFace(GL_BACK);
			glEnable(GL_CULL_FACE);
			glutPostRedisplay();
			fprintf(stdout, "^^^ Back faces are culled.\n");
			break;
		case 2: // cull front faces;
			glCullFace(GL_FRONT);
			glEnable(GL_CULL_FACE);
			glutPostRedisplay();
			fprintf(stdout, "^^^ Front faces are culled.\n");
			break;
		}
		break;
	case 'x':
		polygon_fill_on = 1 - polygon_fill_on;
		if (polygon_fill_on) {
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
			fprintf(stdout, "^^^ Polygon filling enabled.\n");
		}
		else {
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			fprintf(stdout, "^^^ Line drawing enabled.\n");
		}
		glutPostRedisplay();
		break;
	case 'z':
		depth_test_on = 1 - depth_test_on;
		if (depth_test_on) {
			glEnable(GL_DEPTH_TEST);
			fprintf(stdout, "^^^ Depth test enabled.\n");
		}
		else {
			glDisable(GL_DEPTH_TEST);
			fprintf(stdout, "^^^ Depth test disabled.\n");
		}
		glutPostRedisplay();
		break;
	case 'e': // roll counter-clockwise
		roll_angle = 50.0f * CAM_RSPEED * TO_RADIAN;
		RollRotationMatrix = glm::mat3(glm::rotate(glm::mat4(1.0), roll_angle, cv.naxis)); // n축 기준 회전
		cv.vaxis = glm::normalize(RollRotationMatrix * cv.vaxis);
		cv.uaxis = glm::normalize(glm::cross(cv.naxis, cv.vaxis));
		eye = cv.pos, target = eye - cv.naxis, up = cv.vaxis;
		cam.ViewMatrix = glm::lookAt(eye, target, up);
		glutPostRedisplay();
		break;
	case 'q': // roll clockwise
		roll_angle = 50.0f * CAM_RSPEED * TO_RADIAN;
		RollRotationMatrix = glm::mat3(glm::rotate(glm::mat4(1.0), -roll_angle, cv.naxis)); // n축 기준 회전
		cv.vaxis = glm::normalize(RollRotationMatrix * cv.vaxis);
		cv.uaxis = glm::normalize(glm::cross(cv.naxis, cv.vaxis));
		eye = cv.pos, target = eye - cv.naxis, up = cv.vaxis;
		cam.ViewMatrix = glm::lookAt(eye, target, up);
		glutPostRedisplay();
		break;
	}

	// translating functions
	if (!cam.flag_move) return;

	switch (key) { 
	case 'w': // move camera forward
		cv.pos -= cv.naxis * 3.0f * CAM_TSPEED;
		eye = cv.pos, target = eye - cv.naxis, up = cv.vaxis;
		cam.ViewMatrix = glm::lookAt(eye, target, up);
		glutPostRedisplay();
		break;
	case CTRL_W: // move camera upward
		cv.pos += cv.vaxis * CAM_TSPEED;
		eye = cv.pos, target = eye - cv.naxis, up = cv.vaxis;
		cam.ViewMatrix = glm::lookAt(eye, target, up);
		glutPostRedisplay();
		break;
	case 'a': // move camera leftward
		cv.pos += cv.uaxis * CAM_TSPEED;
		eye = cv.pos, target = eye - cv.naxis, up = cv.vaxis;
		cam.ViewMatrix = glm::lookAt(eye, target, up);
		glutPostRedisplay();
		break;
	case 's': // move camera backward
		cv.pos += cv.naxis * 3.0f * CAM_TSPEED;
		eye = cv.pos, target = eye - cv.naxis, up = cv.vaxis;
		cam.ViewMatrix = glm::lookAt(eye, target, up);
		glutPostRedisplay();
		break;
	case CTRL_S: // move camera downward
		cv.pos -= cv.vaxis * CAM_TSPEED;
		eye = cv.pos, target = eye - cv.naxis, up = cv.vaxis;
		cam.ViewMatrix = glm::lookAt(eye, target, up);
		glutPostRedisplay();
		break;
	case 'd': // move camera rightward
		cv.pos -= cv.uaxis * CAM_TSPEED;
		eye = cv.pos, target = eye - cv.naxis, up = cv.vaxis;
		cam.ViewMatrix = glm::lookAt(eye, target, up);
		glutPostRedisplay();
		break;
	case SPACE:
		cv.pos += cv.vaxis * CAM_TSPEED;
		eye = cv.pos, target = eye - cv.naxis, up = cv.vaxis;
		cam.ViewMatrix = glm::lookAt(eye, target, up);
		glutPostRedisplay();
	}
}

int prevx = 0, prevy = 0;
int leftbutton_pressed = 0;
int rightbutton_pressed = 0; // 1 if left button is pressed, 0 otherwise

void mouse(int button, int state, int x, int y) {
	if ((button == GLUT_LEFT_BUTTON)) {
		if (state == GLUT_DOWN) {
			leftbutton_pressed = 1;
			prevx = x; prevy = y;
		}
		else if (state == GLUT_UP) leftbutton_pressed = 0;
	}

	else if ((button == GLUT_RIGHT_BUTTON)) {
		if (state == GLUT_DOWN) {
			rightbutton_pressed = 1;
			prevx = x; prevy = y;
		}
		else if (state == GLUT_UP) rightbutton_pressed = 0;
	}

	glutPostRedisplay();
}

#define CAM_ZSPEED 0.1f

void wheel(int button, int direction, int x, int y) {
	Camera& cam = scene.camera_list[ci].get();
	auto &pers = cam.cam_proj.params.pers;

	if (!cam.flag_rotate_and_zoom) return;

	if (direction < 0) { // scroll up
		if (pers.fovy < 90.0f * TO_RADIAN)
			pers.fovy *= 1.1f;
	}

	else { // scroll down
		if (pers.fovy > 1.0f * TO_RADIAN)
			pers.fovy *= 0.9f;
	}

	cam.ProjectionMatrix = glm::perspective(pers.fovy, pers.aspect, pers.n, pers.f);
	glutPostRedisplay();
}

void motion(int x, int y) {
	Camera& cam = scene.camera_list[ci].get();
	Camera_View& cv = cam.cam_view;

	if (!leftbutton_pressed || !cam.flag_rotate_and_zoom) return;

	glm::vec3 eye = cv.pos, target = eye - cv.naxis, up = cv.vaxis;
	glm::mat3 PitchRotationMatrix, YawRotationMatrix;
	
	int dx = x - prevx, dy = prevy - y; // y좌표는 OpenGL에서 아래로 갈수록 커짐
	prevx = x, prevy = y;
	float yaw_angle = dx * CAM_RSPEED * TO_RADIAN;   // u축 기준 회전
	float pitch_angle = dy * CAM_RSPEED * TO_RADIAN; // v축 기준 회전

	if (pitch_angle != 0.0f) {
		PitchRotationMatrix = glm::mat3(glm::rotate(glm::mat4(1.0), pitch_angle, cv.uaxis)); // u축 기준 회전
		cv.naxis = glm::normalize(PitchRotationMatrix * cv.naxis);
		cv.uaxis = glm::normalize(PitchRotationMatrix * cv.uaxis);
	}

	if (yaw_angle != 0.0f) {
		YawRotationMatrix = glm::mat3(glm::rotate(glm::mat4(1.0), yaw_angle, cv.vaxis)); // v축 기준 회전
		cv.naxis = glm::normalize(YawRotationMatrix * cv.naxis);
		cv.uaxis = glm::normalize(YawRotationMatrix * cv.uaxis);
	}

	cv.uaxis = glm::normalize(glm::cross(cv.naxis, cv.vaxis));
	cv.vaxis = glm::normalize(glm::cross(cv.uaxis, cv.naxis));

	cam.ViewMatrix = glm::lookAt(eye, target, up);

	glutPostRedisplay();
}

void reshape(int width, int height) {
	scene.window.width = width;
	scene.window.height = height;
	scene.window.aspect_ratio = (float)width / height;
	scene.create_camera_list(scene.window.width, scene.window.height, scene.window.aspect_ratio);
	glutPostRedisplay();
}

void timer_scene(int index) {
	scene.clock(0);
	glutPostRedisplay();
	glutTimerFunc(100, timer_scene, 0);
}

void cleanup(void) {
	fprintf(stdout, "^^^ Cleanup done.\n");
	scene.cleanup();
	fprintf(stdout, "^^^ Scene cleanup done.\n");
}

void register_callbacks(void) {
	glutDisplayFunc(display);
	glutMouseFunc(mouse);
	glutMouseWheelFunc(wheel);
	glutMotionFunc(motion);
	glutKeyboardFunc(keyboard);
	glutReshapeFunc(reshape);
 	glutTimerFunc(100, timer_scene, 0);
	glutCloseFunc(cleanup); // Do it yourself!!!
}

void initialize_OpenGL(void) {
	glEnable(GL_DEPTH_TEST); // Default state
	 
	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	glClearColor(0.12f, 0.18f, 0.12f, 1.0f);
}

void initialize_renderer(void) {
	register_callbacks();
	initialize_OpenGL();
	scene.initialize();
}

void initialize_glew(void) {
	GLenum error;

	glewExperimental = GL_TRUE;

	error = glewInit();
	if (error != GLEW_OK) {
		fprintf(stderr, "Error: %s\n", glewGetErrorString(error));
		exit(-1);
	}
	fprintf(stdout, "*********************************************************\n");
	fprintf(stdout, " - GLEW version supported: %s\n", glewGetString(GLEW_VERSION));
	fprintf(stdout, " - OpenGL renderer: %s\n", glGetString(GL_RENDERER));
	fprintf(stdout, " - OpenGL version supported: %s\n", glGetString(GL_VERSION));
	fprintf(stdout, "*********************************************************\n\n");
}

void print_message(const char * m) {
	fprintf(stdout, "%s\n\n", m);
}

void greetings(char *program_name, char messages[][256], int n_message_lines) {
	fprintf(stdout, "**************************************************************\n\n");
	fprintf(stdout, "  PROGRAM NAME: %s\n\n", program_name);
	fprintf(stdout, "    This program was coded for CSE4170/AIE4012 students\n");
	fprintf(stdout, "      of Dept. of Comp. Sci. & Eng., Sogang University.\n\n");

	for (int i = 0; i < n_message_lines; i++)
		fprintf(stdout, "%s\n", messages[i]);
	fprintf(stdout, "\n**************************************************************\n\n");

	initialize_glew();
}

#define N_MESSAGE_LINES 1
void main(int argc, char *argv[]) { 
	char program_name[256] = "Sogang CSE4170/AIE4120 Our_House_GLSL_V_0.55";
	char messages[N_MESSAGE_LINES][256] = { "    - Keys used: 'w' 'a' 's' 'd' 'q' 'e' 'ctrl+w' 'ctrl+s' 'z' 'x' 'c' '1-8' 't' 'drag' 'wheel'" };

	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH | GLUT_MULTISAMPLE);
	glutInitWindowSize(1400, 600);
	glutInitContextVersion(4, 0);
	glutInitContextProfile(GLUT_CORE_PROFILE);
	glutCreateWindow(program_name);

	greetings(program_name, messages, N_MESSAGE_LINES);
	initialize_renderer();

	glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);
	glutMainLoop();
}
