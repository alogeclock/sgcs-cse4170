#define _CRT_SECURE_NO_WARNINGS

#include "Camera.h"
#define TO_RADIAN 0.01745329252f  
#define TO_DEGREE 57.295779513f

void Perspective_Camera::define_camera(int win_width, int win_height, float win_aspect_ratio) {
	glm::mat3 R33_t;
	glm::mat4 T;
	flag_axis = false;

	switch (camera_id) {
	case CAMERA_MAIN:
		flag_valid = true, flag_move = true, flag_rotate_and_zoom = true; 
		
		// let's use glm funtions to set up the initial camera pose
		ViewMatrix = glm::lookAt(glm::vec3(-600.0f, -600.0f, 400.0f), glm::vec3(125.0f, 80.0f, 25.0f), glm::vec3(0.0f, 0.0f, 1.0f));

		cam_view.uaxis = glm::vec3(ViewMatrix[0][0], ViewMatrix[1][0], ViewMatrix[2][0]);
		cam_view.vaxis = glm::vec3(ViewMatrix[0][1], ViewMatrix[1][1], ViewMatrix[2][1]);
		cam_view.naxis = glm::vec3(ViewMatrix[0][2], ViewMatrix[1][2], ViewMatrix[2][2]);
		R33_t = glm::transpose(glm::mat3(ViewMatrix));
		T = glm::mat4(R33_t) * ViewMatrix;
		cam_view.pos = -glm::vec3(T[3][0], T[3][1], T[3][2]); // why does this work?

		view_port.x = 400;  view_port.w = win_width - 400;
		view_port.y = 0; view_port.h = win_height;

		cam_proj.projection_type = CAMERA_PROJECTION_PERSPECTIVE;
		cam_proj.params.pers.fovy = 15.0f * TO_RADIAN;
		cam_proj.params.pers.aspect = view_port.w / view_port.h;  
		cam_proj.params.pers.n = 1.0f;
		cam_proj.params.pers.f = 50000.0f;

		ProjectionMatrix = glm::perspective(cam_proj.params.pers.fovy, cam_proj.params.pers.aspect,
			cam_proj.params.pers.n, cam_proj.params.pers.f);
		if (view_port.w < 0 || view_port.h < 0) view_port.w = 0, view_port.h = 0;
		break;

	case CAMERA_CC_0: // POV of cat
		flag_valid = false, flag_move = false, flag_rotate_and_zoom = true;
		ViewMatrix = glm::lookAt(glm::vec3(204.0f, 117.0f, 15.0f), glm::vec3(205.0f, 50.0f, 15.0f), glm::vec3(0.0f, 0.0f, 1.0f));

		cam_view.uaxis = glm::vec3(ViewMatrix[0][0], ViewMatrix[1][0], ViewMatrix[2][0]);
		cam_view.vaxis = glm::vec3(ViewMatrix[0][1], ViewMatrix[1][1], ViewMatrix[2][1]);
		cam_view.naxis = glm::vec3(ViewMatrix[0][2], ViewMatrix[1][2], ViewMatrix[2][2]);
		R33_t = glm::transpose(glm::mat3(ViewMatrix));
		T = glm::mat4(R33_t) * ViewMatrix;
		cam_view.pos = -glm::vec3(T[3][0], T[3][1], T[3][2]); // why does this work?

		view_port.x = 400;  view_port.w = win_width - 400;
		view_port.y = 0; view_port.h = win_height;

		cam_proj.projection_type = CAMERA_PROJECTION_PERSPECTIVE;
		cam_proj.params.pers.fovy = 45.0f * TO_RADIAN;
		cam_proj.params.pers.aspect = view_port.w / view_port.h;
		cam_proj.params.pers.n = 5.0f;
		cam_proj.params.pers.f = 50000.0f;

		ProjectionMatrix = glm::perspective(cam_proj.params.pers.fovy, cam_proj.params.pers.aspect,
			cam_proj.params.pers.n, cam_proj.params.pers.f);
		if (view_port.w < 0 || view_port.h < 0) view_port.w = 0, view_port.h = 0;
		break;

	case CAMERA_CC_1: // CCTV for the bike room
		flag_valid = false, flag_move = false, flag_rotate_and_zoom = false;
		ViewMatrix = glm::lookAt(glm::vec3(15.0f, 145.0f, 40.00f), glm::vec3(60.0f, 115.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f));

		cam_view.uaxis = glm::vec3(ViewMatrix[0][0], ViewMatrix[1][0], ViewMatrix[2][0]);
		cam_view.vaxis = glm::vec3(ViewMatrix[0][1], ViewMatrix[1][1], ViewMatrix[2][1]);
		cam_view.naxis = glm::vec3(ViewMatrix[0][2], ViewMatrix[1][2], ViewMatrix[2][2]);
		R33_t = glm::transpose(glm::mat3(ViewMatrix));
		T = glm::mat4(R33_t) * ViewMatrix;
		cam_view.pos = -glm::vec3(T[3][0], T[3][1], T[3][2]); // why does this work?

		view_port.x = 400;  view_port.w = win_width - 400;
		view_port.y = 0; view_port.h = win_height;

		cam_proj.projection_type = CAMERA_PROJECTION_PERSPECTIVE;
		cam_proj.params.pers.fovy = 45.0f * TO_RADIAN;
		cam_proj.params.pers.aspect = view_port.w / view_port.h;
		cam_proj.params.pers.n = 1.0f;
		cam_proj.params.pers.f = 50000.0f;

		ProjectionMatrix = glm::perspective(cam_proj.params.pers.fovy, cam_proj.params.pers.aspect,
			cam_proj.params.pers.n, cam_proj.params.pers.f);
		if (view_port.w < 0 || view_port.h < 0) view_port.w = 0, view_port.h = 0;
		break;

	case CAMERA_CC_2: // CCTV for the right side of the house
		flag_valid = false, flag_move = false, flag_rotate_and_zoom = false;
		ViewMatrix = glm::lookAt(glm::vec3(175.5f, 20.0f, 40.0f), glm::vec3(205.0f, 105.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f));

		cam_view.uaxis = glm::vec3(ViewMatrix[0][0], ViewMatrix[1][0], ViewMatrix[2][0]);
		cam_view.vaxis = glm::vec3(ViewMatrix[0][1], ViewMatrix[1][1], ViewMatrix[2][1]);
		cam_view.naxis = glm::vec3(ViewMatrix[0][2], ViewMatrix[1][2], ViewMatrix[2][2]);
		R33_t = glm::transpose(glm::mat3(ViewMatrix));
		T = glm::mat4(R33_t) * ViewMatrix;
		cam_view.pos = -glm::vec3(T[3][0], T[3][1], T[3][2]); // why does this work?

		view_port.x = 400;  view_port.w = win_width - 400;
		view_port.y = 0; view_port.h = win_height;

		cam_proj.projection_type = CAMERA_PROJECTION_PERSPECTIVE;
		cam_proj.params.pers.fovy = 45.0f * TO_RADIAN;
		cam_proj.params.pers.aspect = view_port.w / view_port.h;
		cam_proj.params.pers.n = 1.0f;
		cam_proj.params.pers.f = 50000.0f;

		ProjectionMatrix = glm::perspective(cam_proj.params.pers.fovy, cam_proj.params.pers.aspect,
			cam_proj.params.pers.n, cam_proj.params.pers.f);
		if (view_port.w < 0 || view_port.h < 0) view_port.w = 0, view_port.h = 0;
		break;

	case CAMERA_CC_3: // CCTV for the center of the house
		flag_valid = false, flag_move = false, flag_rotate_and_zoom = false;
		ViewMatrix = glm::lookAt(glm::vec3(175.0f, 115.0f, 40.0f), glm::vec3(80.0f, 80.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f));

		cam_view.uaxis = glm::vec3(ViewMatrix[0][0], ViewMatrix[1][0], ViewMatrix[2][0]);
		cam_view.vaxis = glm::vec3(ViewMatrix[0][1], ViewMatrix[1][1], ViewMatrix[2][1]);
		cam_view.naxis = glm::vec3(ViewMatrix[0][2], ViewMatrix[1][2], ViewMatrix[2][2]);
		R33_t = glm::transpose(glm::mat3(ViewMatrix));
		T = glm::mat4(R33_t) * ViewMatrix;
		cam_view.pos = -glm::vec3(T[3][0], T[3][1], T[3][2]); // why does this work?

		view_port.x = 400;  view_port.w = win_width - 400;
		view_port.y = 0; view_port.h = win_height;

		cam_proj.projection_type = CAMERA_PROJECTION_PERSPECTIVE;
		cam_proj.params.pers.fovy = 45.0f * TO_RADIAN;
		cam_proj.params.pers.aspect = view_port.w / view_port.h;
		cam_proj.params.pers.n = 1.0f;
		cam_proj.params.pers.f = 50000.0f;

		ProjectionMatrix = glm::perspective(cam_proj.params.pers.fovy, cam_proj.params.pers.aspect,
			cam_proj.params.pers.n, cam_proj.params.pers.f);
		if (view_port.w < 0 || view_port.h < 0) view_port.w = 0, view_port.h = 0;
		break;
	}
}

void Orthographic_Camera::define_camera(int win_width, int win_height, float win_aspect_ratio) {
	auto ortho = cam_proj.params.ortho;
	flag_axis = false;
	
	switch (camera_id) {
	case CAMERA_FRONT:
		flag_valid = true, flag_move = false, flag_rotate_and_zoom = false;
		ViewMatrix = glm::lookAt(glm::vec3(-125.0f, 80.0f, 25.0f), glm::vec3(125.0f, 80.0f, 25.0f), glm::vec3(0.0f, 0.0f, 1.0f));

		cam_view.pos = glm::vec3(glm::vec3(-125.0f, 80.0f, 25.0f));
		cam_view.uaxis = glm::vec3(ViewMatrix[0][0], ViewMatrix[1][0], ViewMatrix[2][0]);
		cam_view.vaxis = glm::vec3(ViewMatrix[0][1], ViewMatrix[1][1], ViewMatrix[2][1]);
		cam_view.naxis = glm::vec3(ViewMatrix[0][2], ViewMatrix[1][2], ViewMatrix[2][2]);
		
		cam_proj.projection_type = CAMERA_PROJECTION_ORTHOGRAPHIC;
		ortho.left = -100.0f;
		ortho.right = 100.0f;
		ortho.bottom = -50.0f;
		ortho.top = 50.0f;
		ortho.n = 0.0f;
		ortho.f = 1000.0f;

		// float left, right, botton, top, n, f;
		ProjectionMatrix = glm::ortho(ortho.left, ortho.right, ortho.bottom, ortho.top, ortho.n, ortho.f);
		view_port.x = 0, view_port.y = win_height - 200, view_port.w = 400, view_port.h = 200;

		break;
	case CAMERA_TOP:
		flag_valid = true, flag_move = false, flag_rotate_and_zoom = false;
		ViewMatrix = glm::lookAt(glm::vec3(125.0f, 80.0f, 175.0f), glm::vec3(125.0f, 80.0f, 25.0f), glm::vec3(0.0f, 1.0f, 0.0f));

		cam_view.pos = glm::vec3(125.0f, 80.0f, 175.0f);
		cam_view.uaxis = glm::vec3(ViewMatrix[0][0], ViewMatrix[1][0], ViewMatrix[2][0]);
		cam_view.vaxis = glm::vec3(ViewMatrix[0][1], ViewMatrix[1][1], ViewMatrix[2][1]);
		cam_view.naxis = glm::vec3(ViewMatrix[0][2], ViewMatrix[1][2], ViewMatrix[2][2]);

		cam_proj.projection_type = CAMERA_PROJECTION_ORTHOGRAPHIC;
		ortho.left = -200.0f;
		ortho.right = 200.0f;
		ortho.bottom = -100.0f;
		ortho.top = 100.0f;
		ortho.n = 0.0f;
		ortho.f = 1000.0f;

		// float left, right, botton, top, n, f;
		ProjectionMatrix = glm::ortho(ortho.left, ortho.right, ortho.bottom, ortho.top, ortho.n, ortho.f);
		view_port.x = 0, view_port.y = win_height - 400, view_port.w = 400, view_port.h = 200;

		break;

	case CAMERA_SIDE:
		flag_valid = true, flag_move = false, flag_rotate_and_zoom = false;
		ViewMatrix = glm::lookAt(glm::vec3(125.0f, 200.0f, 25.0f), glm::vec3(125.0f, 80.0f, 25.0f), glm::vec3(0.0f, 0.0f, 1.0f));

		cam_view.pos = glm::vec3(125.0f, 200.0f, 25.0f);
		cam_view.uaxis = glm::vec3(ViewMatrix[0][0], ViewMatrix[1][0], ViewMatrix[2][0]);
		cam_view.vaxis = glm::vec3(ViewMatrix[0][1], ViewMatrix[1][1], ViewMatrix[2][1]);
		cam_view.naxis = glm::vec3(ViewMatrix[0][2], ViewMatrix[1][2], ViewMatrix[2][2]);

		cam_proj.projection_type = CAMERA_PROJECTION_ORTHOGRAPHIC;
		ortho.left = -135.0f;
		ortho.right = 165.0f;
		ortho.bottom = -75.0f;
		ortho.top = 75.0f;
		ortho.n = 0.0f;
		ortho.f = 1000.0f;

		ProjectionMatrix = glm::ortho(ortho.left, ortho.right, ortho.bottom, ortho.top, ortho.n, ortho.f);
		view_port.x = 0, view_port.y = win_height - 600, view_port.w = 400, view_port.h = 200;
		break;
	}
}

