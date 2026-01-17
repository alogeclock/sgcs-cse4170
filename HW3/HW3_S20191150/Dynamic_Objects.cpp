#define _CRT_SECURE_NO_WARNINGS

#include "Scene_Definitions.h"

void Tiger_D::define_object() {
#define N_TIGER_FRAMES 12
	glm::mat4* cur_MM;
	Material* cur_material;
	flag_valid = false;

	for (int i = 0; i < N_TIGER_FRAMES; i++) {
		object_frames.emplace_back();
		sprintf(object_frames[i].filename, "Data/Tiger_%d%d_triangles_vnt.geom", i / 10, i % 10);
		object_frames[i].n_fields = 8;
		object_frames[i].front_face_mode = GL_CW;
		object_frames[i].prepare_geom_of_static_object();

		object_frames[i].instances.emplace_back();
		cur_MM = &(object_frames[i].instances.back().ModelMatrix);
		*cur_MM = glm::scale(glm::mat4(1.0f), glm::vec3(0.2f, 0.2f, 0.2f));
		cur_material = &(object_frames[i].instances.back().material);
		cur_material->emission = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
		cur_material->ambient = glm::vec4(0.329412f, 0.223529f, 0.027451f, 1.0f);
		cur_material->diffuse = glm::vec4(0.780392f, 0.568627f, 0.113725f, 1.0f);
		cur_material->specular = glm::vec4(0.992157f, 0.941176f, 0.807843f, 1.0f);
		cur_material->exponent = 128.0f * 0.21794872f;
	}
}

void Cow_D::define_object() {
#define N_FRAMES_COW_1 1
#define N_FRAMES_COW_2 1
	glm::mat4* cur_MM;
	Material* cur_material;
	flag_valid = false;
	switch (object_id) {

		int n_frames;
	case DYNAMIC_OBJECT_COW_1:
		n_frames = N_FRAMES_COW_1;
		for (int i = 0; i < n_frames; i++) {
			object_frames.emplace_back();
			strcpy(object_frames[i].filename, "Data/cow_vn.geom");
			object_frames[i].n_fields = 6;
			object_frames[i].front_face_mode = GL_CCW;
			object_frames[i].prepare_geom_of_static_object();
			object_frames[i].instances.emplace_back();
			cur_MM = &(object_frames[i].instances.back().ModelMatrix);
			*cur_MM = glm::scale(glm::mat4(1.0f), glm::vec3(30.0f, 30.0f, 30.0f));
			cur_material = &(object_frames[i].instances.back().material);
			cur_material->emission = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
			cur_material->ambient = glm::vec4(0.329412f, 0.223529f, 0.027451f, 1.0f);
			cur_material->diffuse = glm::vec4(0.780392f, 0.568627f, 0.113725f, 1.0f);
			cur_material->specular = glm::vec4(0.992157f, 0.941176f, 0.807843f, 1.0f);
			cur_material->exponent = 128.0f * 0.21794872f;
		}
		break;
	case DYNAMIC_OBJECT_COW_2:
		n_frames = N_FRAMES_COW_2;
		for (int i = 0; i < n_frames; i++) {
			object_frames.emplace_back();
			strcpy(object_frames[i].filename, "Data/cow_vn.geom");
			object_frames[i].n_fields = 6;
			object_frames[i].front_face_mode = GL_CCW;
			object_frames[i].prepare_geom_of_static_object();

			object_frames[i].instances.emplace_back();
			cur_MM = &(object_frames[i].instances.back().ModelMatrix);
			*cur_MM = glm::scale(glm::mat4(1.0f), glm::vec3(30.0f, 30.0f, 30.0f));
			cur_material = &(object_frames[i].instances.back().material);
			glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
			cur_material->ambient = glm::vec4(0.25f, 0.25f, 0.25f, 1.0f);
			cur_material->diffuse = glm::vec4(0.4f, 0.4f, 0.4f, 1.0f);
			cur_material->specular = glm::vec4(0.774597f, 0.774597f, 0.774597f, 1.0f);
			cur_material->exponent = 128.0f * 0.6f;
		}
		break;
	}
}

void Wolf_D::define_object() {
#define N_WOLF_FRAMES 17
	glm::mat4* cur_MM;
	Material* cur_material;
	flag_valid = true;

	for (int i = 0; i < N_WOLF_FRAMES; i++) {
		object_frames.emplace_back();
		sprintf(object_frames[i].filename, "Data/dynamic_objects/wolf/wolf_%d%d_vnt.geom", i / 10, i % 10);
		object_frames[i].n_fields = 8;
		object_frames[i].front_face_mode = GL_CCW;
		object_frames[i].prepare_geom_of_static_object();

		object_frames[i].instances.emplace_back();
		cur_MM = &(object_frames[i].instances.back().ModelMatrix);
		*cur_MM = glm::mat4(1.0f);
		*cur_MM = glm::rotate(*cur_MM, 90.0f * TO_RADIAN, glm::vec3(1.0f, 0.0f, 0.0f));
		*cur_MM = glm::scale(*cur_MM, glm::vec3(20.0f, 20.0f, 20.0f));
		cur_material = &(object_frames[i].instances.back().material);
		cur_material->emission = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
		cur_material->ambient = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
		cur_material->diffuse = glm::vec4(0.9922f, 0.9922f, 0.9922f, 1.0f);
		cur_material->specular = glm::vec4(0.1184f, 0.0665f, 0.0512f, 1.0f);
		cur_material->exponent = 50.334717f;
	}

	// 10 + x, 160 - y
	path.push_back({ 45.0f, 24.0f, 0.0f }); path.push_back({ 56.0f, 20.0f, 0.0f });
	path.push_back({ 68.0f, 23.0f, 0.0f }); path.push_back({ 78.0f, 34.0f, 0.0f });
	path.push_back({ 82.0f, 51.0f, 0.0f }); path.push_back({ 83.0f, 70.0f, 0.0f });
	path.push_back({ 90.0f, 84.0f, 0.0f }); path.push_back({ 97.0f, 92.0f, 0.0f });
	path.push_back({ 107.0f, 94.0f, 0.0f }); path.push_back({ 121.0f, 90.0f, 0.0f });

	path.push_back({ 127.0f, 79.0f, 0.0f }); path.push_back({ 123.0f, 67.0f, 0.0f });
	path.push_back({ 115.0f, 58.0f, 0.0f }); path.push_back({ 110.0f, 49.0f, 0.0f });
	path.push_back({ 112.0f, 37.0f, 0.0f }); path.push_back({ 113.0f, 28.0f, 0.0f });
	path.push_back({ 119.0f, 23.0f, 0.0f }); path.push_back({ 129.0f, 22.0f, 0.0f });
	path.push_back({ 140.0f, 28.0f, 0.0f }); path.push_back({ 149.0f, 35.0f, 0.0f });

	path.push_back({ 152.0f, 31.0f, 0.0f }); path.push_back({ 144.0f, 25.0f, 0.0f });
	path.push_back({ 129.0f, 22.0f, 0.0f }); path.push_back({ 119.0f, 23.0f, 0.0f });
	path.push_back({ 110.0f, 28.0f, 0.0f }); path.push_back({ 106.0f, 37.0f, 0.0f });
	path.push_back({ 107.0f, 49.0f, 0.0f }); path.push_back({ 115.0f, 58.0f, 0.0f });
	path.push_back({ 123.0f, 67.0f, 0.0f }); path.push_back({ 127.0f, 79.0f, 0.0f });

	path.push_back({ 121.0f, 90.0f, 0.0f }); path.push_back({ 107.0f, 94.0f, 0.0f });
	path.push_back({ 97.0f, 92.0f, 0.0f }); path.push_back({ 90.0f, 84.0f, 0.0f });
	path.push_back({ 83.0f, 70.0f, 0.0f }); path.push_back({ 82.0f, 51.0f, 0.0f });
	path.push_back({ 78.0f, 34.0f, 0.0f }); path.push_back({ 68.0f, 23.0f, 0.0f });
	path.push_back({ 46.0f, 20.0f, 0.0f }); path.push_back({ 31.0f, 27.0f, 0.0f }); 
	path.push_back({ 25.0f, 36.0f, 0.0f }); path.push_back({ 28.0f, 49.0f, 0.0f }); 
	path.push_back({ 35.0f, 45.0f, 0.0f });path.push_back({ 37.0f, 33.0f, 0.0f });
}

void Spider_D::define_object() {
#define N_SPIDER_FRAMES 12
	glm::mat4* cur_MM;
	Material* cur_material;
	flag_valid = true;

	for (int i = 0; i < N_SPIDER_FRAMES; i++) {
		object_frames.emplace_back();
		sprintf(object_frames[i].filename, "Data/dynamic_objects/spider/spider_vnt_%d%d.geom", i / 10, i % 10);
		object_frames[i].n_fields = 8;
		object_frames[i].front_face_mode = GL_CCW;
		object_frames[i].prepare_geom_of_static_object();

		object_frames[i].instances.emplace_back();
		cur_MM = &(object_frames[i].instances.back().ModelMatrix);
		*cur_MM = glm::rotate(*cur_MM, 90.0f * TO_RADIAN, glm::vec3(1.0f, 0.0f, 0.0f));
		*cur_MM = glm::scale(*cur_MM, glm::vec3(7.5f, 7.5f, 7.5f));
		cur_material = &(object_frames[i].instances.back().material);
		cur_material->emission = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
		cur_material->ambient = glm::vec4(0.5f, 0.5f, 0.5f, 1.0f);
		cur_material->diffuse = glm::vec4(0.9f, 0.5f, 0.1f, 1.0f);
		cur_material->specular = glm::vec4(0.5f, 0.5f, 0.5f, 1.0f);
		cur_material->exponent = 11.334717f;
	}

	path.push_back({ 53.0f,  71.0f, 0.0f }); path.push_back({ 54.0f,  77.0f, 0.0f });
	path.push_back({ 77.0f,  84.0f, 0.0f }); path.push_back({ 86.0f,  94.0f, 0.0f });
	path.push_back({ 94.0f, 95.0f, 0.0f }); path.push_back({ 108.0f, 103.0f, 0.0f });
	path.push_back({ 117.0f, 108.0f, 0.0f }); path.push_back({ 129.0f, 105.0f, 0.0f });
	path.push_back({ 138.0f, 106.0f, 0.0f }); path.push_back({ 148.0f, 108.0f, 0.0f });

	path.push_back({ 162.0f, 114.0f, 0.0f }); path.push_back({ 173.0f, 124.0f, 0.0f });
	path.push_back({ 170.0f, 138.0f, 0.0f }); path.push_back({ 161.0f, 128.0f, 0.0f });
	path.push_back({ 157.0f, 126.0f, 0.0f }); path.push_back({ 162.0f, 114.0f, 0.0f });
	path.push_back({ 169.0f, 103.0f, 0.0f }); path.push_back({ 177.0f,  99.0f, 0.0f });
	path.push_back({ 188.0f,  98.0f, 0.0f }); path.push_back({ 201.0f, 102.0f, 0.0f });

	path.push_back({ 203.0f, 119.0f, 0.0f }); path.push_back({ 203.0f, 117.0f, 0.0f });
	path.push_back({ 202.0f, 116.0f, 0.0f }); path.push_back({ 201.0f, 115.0f, 0.0f });
	path.push_back({ 203.0f, 107.0f, 0.0f }); path.push_back({ 201.0f, 102.0f, 0.0f });
	path.push_back({ 188.0f,  98.0f, 0.0f }); path.push_back({ 177.0f,  99.0f, 0.0f });
	path.push_back({ 169.0f, 103.0f, 0.0f }); path.push_back({ 162.0f, 114.0f, 0.0f });

	path.push_back({ 157.0f, 126.0f, 0.0f }); path.push_back({ 161.0f, 128.0f, 0.0f });
	path.push_back({ 170.0f, 138.0f, 0.0f }); path.push_back({ 173.0f, 124.0f, 0.0f });
	path.push_back({ 162.0f, 114.0f, 0.0f }); path.push_back({ 148.0f, 108.0f, 0.0f });
	path.push_back({ 138.0f, 106.0f, 0.0f }); path.push_back({ 129.0f, 105.0f, 0.0f });
	path.push_back({ 117.0f, 108.0f, 0.0f }); path.push_back({ 108.0f, 103.0f, 0.0f });

	path.push_back({ 98.0f, 107.0f, 0.0f }); path.push_back({ 89.0f,  95.0f, 0.0f });
	path.push_back({ 77.0f,  86.0f, 0.0f }); path.push_back({ 54.0f,  83.0f, 0.0f });
	path.push_back({ 53.0f,  81.0f, 0.0f }); path.push_back({ 42.0f,  85.0f, 0.0f }); 
	path.push_back({ 38.0f,  83.0f, 0.0f }); path.push_back({ 33.0f,  81.0f, 0.0f });
	path.push_back({ 37.0f,  80.0f, 0.0f }); path.push_back({ 30.0f,  89.0f, 0.0f });

	path.push_back({ 25.0f,  94.0f, 0.0f }); path.push_back({ 30.0f, 100.0f, 0.0f }); 
	path.push_back({ 41.0f,  99.0f, 0.0f });
}

void Dynamic_Object::draw_object(glm::mat4& ViewMatrix, glm::mat4& ProjectionMatrix, SHADER_ID shader_kind,
#define N_WOLF_PATH 44
#define N_SPIDER_PATH 53
	std::vector<std::reference_wrapper<Shader>>& shader_list, int time_stamp) {
	int cur_object_index = time_stamp % object_frames.size();
	Static_Object& cur_object = object_frames[cur_object_index];
	glFrontFace(cur_object.front_face_mode);

	int pi, npi, nnpi; 
	float t = 0.0f, rotation_angle = 0.0f;
	glm::vec3 dir, ndir;
	float angle, nangle, diff;

	float tau = 2.0f * 3.141592f;

	glm::mat4 ModelMatrix = glm::mat4(1.0f);
	switch (object_id) {
	case DYNAMIC_OBJECT_WOLF:
		pi = (time_stamp * 20) % 2200 / 50.0f; npi = (pi + 1) % N_WOLF_PATH; nnpi = (npi + 1) % N_WOLF_PATH;
		t = (float)(time_stamp * 20 % 50) / 50.0f;
		dir = path[pi] - path[npi]; ndir = path[npi] - path[nnpi];
		angle = atan2f(dir.y, dir.x); nangle = atan2f(ndir.y, ndir.x);
		diff = fmodf(nangle - angle, tau);
		
		if (diff > 3.141592f) diff -= tau;
		else if (diff < -3.141592f) diff += tau;
		
		ModelMatrix = glm::translate(ModelMatrix, glm::vec3((1-t) * path[pi].x + t * path[npi].x, (1-t) * path[pi].y + t * path[npi].y, 0.0f));
		ModelMatrix = glm::rotate(ModelMatrix, -90.0f * TO_RADIAN + angle + t * diff, glm::vec3(0.0f, 0.0f, 1.0f));
		break;
	case DYNAMIC_OBJECT_SPIDER:
		pi = (time_stamp * 5) % 2650 / 50.0f; npi = (pi + 1) % N_SPIDER_PATH; nnpi = (npi + 1) % N_SPIDER_PATH;
		t = (float)(time_stamp * 5 % 50) / 50.0f;
		dir = path[pi] - path[npi]; ndir = path[npi] - path[nnpi];
		angle = atan2f(dir.y, dir.x); nangle = atan2f(ndir.y, ndir.x);
		diff = fmodf(nangle - angle, tau);

		if (diff > 3.141592f) diff -= tau;
		else if (diff < -3.141592f) diff += tau;

		ModelMatrix = glm::translate(ModelMatrix, glm::vec3((1 - t) * path[pi].x + t * path[npi].x, (1 - t) * path[pi].y + t * path[npi].y, 0.0f));
		ModelMatrix = glm::rotate(ModelMatrix, -90.0f * TO_RADIAN + angle + t * diff, glm::vec3(0.0f, 0.0f, 1.0f));
		ModelMatrix = glm::scale(ModelMatrix, glm::vec3(1.0f, 1.0f, -1.0f));
		break;
	}

	for (int i = 0; i < cur_object.instances.size(); i++) {
		glm::mat4 ModelViewProjectionMatrix = ProjectionMatrix * ViewMatrix * ModelMatrix * cur_object.instances[i].ModelMatrix;
		switch (shader_kind) {
		case SHADER_SIMPLE:
			Shader_Simple* shader_simple_ptr = static_cast<Shader_Simple*>(&shader_list[shader_ID_mapper[shader_kind]].get());
			glUseProgram(shader_simple_ptr->h_ShaderProgram);
			glUniformMatrix4fv(shader_simple_ptr->loc_ModelViewProjectionMatrix, 1, GL_FALSE,
				&ModelViewProjectionMatrix[0][0]);
			glUniform3f(shader_simple_ptr->loc_primitive_color, cur_object.instances[i].material.diffuse.r,
				cur_object.instances[i].material.diffuse.g, cur_object.instances[i].material.diffuse.b);
			break;
		}
		glBindVertexArray(cur_object.VAO);
		glDrawArrays(GL_TRIANGLES, 0, 3 * cur_object.n_triangles);
		glBindVertexArray(0);
		glUseProgram(0);
	}
}