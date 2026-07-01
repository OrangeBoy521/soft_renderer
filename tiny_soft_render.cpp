#include <iostream>
#include <limits>
#include <vector>

#include "camera.h"
#include "Draw.h"
#include "Gememory.h"
#include "imageOutput.h"
#include "light.h"
#include "matrix.h"
#include "MiniFB.h"
#include "texture.h"
#include "tgaimage.h"
#include "vector.h"

constexpr TGAColor white = { 255, 255, 255, 255 };// attention, BGRA order
constexpr TGAColor green = { 0, 255,   0, 255 };
constexpr TGAColor red = { 0,   0, 255, 255 };
constexpr TGAColor blue = { 255, 128,  64, 255 };
constexpr TGAColor yellow = { 0, 200, 255, 255 };

extern const int imagewidth = 1920;
extern const int imageheight = 1080;

extern const int shadowmap_size = 1024;

int main(int argc, char** argv) {
	//创建窗口
	mfb_window* window = mfb_open("Test", imagewidth, imageheight);
	if (!window)
	{
		return -1;
	}
	std::vector<uint32_t> framebuffer(imagewidth * imageheight);
	std::vector<float> depthbuffer(imagewidth * imageheight, FLT_MAX);
	std::vector<float> shadowmap(shadowmap_size * shadowmap_size, -FLT_MAX);
	TGAImage result_image(imagewidth, imageheight, TGAImage::RGB);
	TGAImage shadowmap_image(shadowmap_size, shadowmap_size, TGAImage::RGBA);

	//std::string obj_path = "obj/nezha.obj";
	//std::string tex_path = "obj/nezha.png";
	//std::string head = "obj/";

	//if (argc < 2)
	//{
	//	std::cout << "Input the obj_name:  ";
	//	std::cin >> obj_path;
	//	obj_path = head + obj_path + ".obj";
	//	tex_path = obj_path;
	//	tex_path.replace(tex_path.find(".obj"), 4, ".png");
	//	std::cout << "loading the obj: " << obj_path << std::endl;
	//}
	//else
	//{
	//	std::string user_input = argv[1];
	//	if (user_input.find(".obj") == std::string::npos)
	//	{
	//		obj_path = head + user_input + ".obj";
	//		tex_path = head + user_input + ".png";
	//	}
	//	else
	//	{
	//		obj_path = head + user_input;
	//		tex_path = head + user_input;
	//		tex_path = head + user_input;
	//		tex_path.replace(tex_path.find(".obj"), 4, ".png");
	//	}

	//	std::cout << "Loading model: " << obj_path << std::endl;
	//}

	Gememory geometry;
	geometry.read_obj("obj/nezha.obj");
	Texture tex;
	tex.load("obj/nezha.png");
	Light light;
	Camera camera;

	int positionIdxsCount = geometry.positionIdxs.size();
	float aspect = static_cast<float>(imagewidth) / imageheight;

	float angle_Z = 0, angle_Y = 0.0f, angle_X = 0.0f;
	float scale_X = 1.0f, scale_Y = 1.0f, scale_Z = 1.0f;

	bool mouseDragging = false;
	int lastMouseX = 0, lastMouseY = 0;

	bool dragging = false, needsRedraw = true;
	int lastX = 0, lastY = 0;
	float panX = 0.0f, panY = 0.0f;
	float last_wheel = 0.0f;

	do {

		MSG msg;
		while (PeekMessage(&msg, window->hwnd, 0, 0, PM_REMOVE)) {
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		// 鼠标旋转
		if (window->mouse_left_down)
		{
			if (!dragging)
			{
				dragging = true;
				lastX = window->mouse_x;
				lastY = window->mouse_y;
			}
			else
			{
				float dx = (float)(window->mouse_x - lastX);
				float dy = (float)(window->mouse_y - lastY);

				angle_Y += dx * 0.3f;
				angle_X += dy * 0.3f;

				lastX = window->mouse_x;
				lastY = window->mouse_y;
			}
		}
		else
		{
			dragging = false;
		}

		// 键盘平移
		const float panSpeed = 0.02f;

		if (GetAsyncKeyState(VK_LEFT) & 0x8000) { panX += panSpeed; needsRedraw = true; }
		if (GetAsyncKeyState(VK_RIGHT) & 0x8000) { panX -= panSpeed; needsRedraw = true; }
		if (GetAsyncKeyState(VK_UP) & 0x8000) { panY += panSpeed; needsRedraw = true; }
		if (GetAsyncKeyState(VK_DOWN) & 0x8000) { panY -= panSpeed; needsRedraw = true; }
		if (GetAsyncKeyState('R') & 0x8000)
		{
			angle_X = 0.0f;
			angle_Y = 0.0f;
			angle_Z = 0.0f;
			panX = 0.0f;
			panY = 0.0f;
			scale_X = scale_Y = scale_Z = 1.0f;
			needsRedraw = true;
		}

		if (window->mouse_wheel != last_wheel)
		{
			float delta = window->mouse_wheel - last_wheel;
			float zoomFactor = 1.0f + delta * 0.1f;
			scale_X *= zoomFactor;
			scale_Y *= zoomFactor;
			scale_Z *= zoomFactor;
			last_wheel = window->mouse_wheel;
			needsRedraw = true;
		}

		fill(framebuffer.begin(), framebuffer.end(), 0);
		fill(depthbuffer.begin(), depthbuffer.end(), FLT_MAX);
		fill(shadowmap.begin(), shadowmap.end(), -FLT_MAX);


		matrix4x4 scale = Scale(scale_X, scale_Y, scale_Z);
		matrix4x4 rotateZ = RotateZ(angle_Z);
		matrix4x4 rotateY = RotateY(angle_Y);
		matrix4x4 rotateX = RotateX(angle_X);
		matrix4x4 translate = Translation(panX, panY, -2.0f);
		matrix4x4 model_matrix = translate * rotateZ * rotateY * rotateX * scale;
		matrix4x4 view_matrix = camera.lookatmatrix();
		matrix4x4 perject_matrix = Perspective(60., aspect, 1, 100);

		matrix4x4 light_matrix = LightView_Direction(light);

		matrix4x4 normal_matrix = rotateZ * rotateY * rotateX * scale;
		matrix4x4 model_matrix_invertranse = normal_matrix.inverse().transpose();

		for (int i = 0; i < positionIdxsCount; ++i)
		{
			vector3 vertex_idx = geometry.positionIdxs[i];
			vector3 uv_idx = geometry.texCoordIdxs[i];
			vector3 normal_idx = geometry.normalIdxs[i];

			vector4 point1 = geometry.vertexs[vertex_idx[0]].toVector4Point();
			vector4 point2 = geometry.vertexs[vertex_idx[1]].toVector4Point();
			vector4 point3 = geometry.vertexs[vertex_idx[2]].toVector4Point();

			vector4 world_point1 = (model_matrix * point1).divideW();
			vector4 world_point2 = (model_matrix * point2).divideW();
			vector4 world_point3 = (model_matrix * point3).divideW();


			generateShadowMap(shadowmap, shadowmap_image, light_matrix, world_point1, world_point2, world_point3);
		}

		for (int i = 0; i < positionIdxsCount; ++i)
		{

			vector3 vertex_idx = geometry.positionIdxs[i];
			vector3 uv_idx = geometry.texCoordIdxs[i];
			vector3 normal_idx = geometry.normalIdxs[i];

			vector4 point1 = geometry.vertexs[vertex_idx[0]].toVector4Point();
			vector4 point2 = geometry.vertexs[vertex_idx[1]].toVector4Point();
			vector4 point3 = geometry.vertexs[vertex_idx[2]].toVector4Point();



			vector4 normal1 = geometry.normals[normal_idx[0]].toVector4Vector();
			vector4 normal2 = geometry.normals[normal_idx[1]].toVector4Vector();
			vector4 normal3 = geometry.normals[normal_idx[2]].toVector4Vector();

			vector2 uv1 = geometry.texcoords[uv_idx[0]];
			vector2 uv2 = geometry.texcoords[uv_idx[1]];
			vector2 uv3 = geometry.texcoords[uv_idx[2]];



			vector4 world_point1 = (model_matrix * point1).divideW();
			vector4 world_point2 = (model_matrix * point2).divideW();
			vector4 world_point3 = (model_matrix * point3).divideW();



			vector4 world_normal1 = (model_matrix_invertranse * normal1).normalize();
			vector4 world_normal2 = (model_matrix_invertranse * normal2).normalize();
			vector4 world_normal3 = (model_matrix_invertranse * normal3).normalize();


			matrix4x4 MVP = perject_matrix * view_matrix * model_matrix;
			point1 = MVP * point1;
			point2 = MVP * point2;
			point3 = MVP * point3;

			float w1 = -point1.w, w2 = -point2.w, w3 = -point3.w;

			point1 *= 1 / point1.w;
			point2 *= 1 / point2.w;
			point3 *= 1 / point3.w;

			matrix4x4 viewport_matrix = Viewport(imagewidth, imageheight);
			point1 = viewport_matrix * point1;
			point2 = viewport_matrix * point2;
			point3 = viewport_matrix * point3;

			point1.w = w1;
			point2.w = w2;
			point3.w = w3;

			rasterization_ByWindow(point1, point2, point3, framebuffer, depthbuffer, tex, uv1, uv2, uv3, world_point1, world_point2, world_point3, world_normal1, world_normal2, world_normal3, light, camera, shadowmap, result_image);

		}
		if (mfb_update(window, framebuffer.data()) < 0)
		{
			break;
		}

	} while (mfb_wait_sync(window));

	shadowmap_image.write_tga_file("shadowmap.tga");
	result_image.write_tga_file("result_image.tga");
	std::cout << "Done!" << std::endl;
	return 0;
}

