#pragma once
#ifndef DRAW_H
#define DRAW_H

#include <algorithm>
#include <cmath>

#include "light.h"
#include "texture.h"
#include "tgaimage.h"
#include "vector.h"

extern const int imagewidth;
extern  const int imageheight;

void line(const vector3& point1, const vector3& point2, TGAImage& framebuffer, const TGAColor& color) {
	int ax = point1.x, ay = point1.y, bx = point2.x, by = point2.y;
	bool steep = std::abs(ax - bx) < std::abs(ay - by);
	if (steep) { // if the line is steep, we transpose the image
		std::swap(ax, ay);
		std::swap(bx, by);
	}
	if (ax > bx) { // make it left−to−right
		std::swap(ax, bx);
		std::swap(ay, by);
	}

	int y = ay;
	int ierror = 0;
	for (int x = ax; x <= bx; x++) {
		float t = (x - ax) / static_cast<float>(bx - ax);
		if (steep) // if transposed, de−transpose
			framebuffer.set(y, x, color);
		else
			framebuffer.set(x, y, color);

		ierror += 2 * std::abs(by - ay);
		y += (by > ay ? 1 : -1) * (ierror > bx - ax);
		ierror -= 2 * (bx - ax) * (ierror > bx - ax);
	}
}

bool IsInTriangle(const vector2& A, const vector2& B, const vector2& C, const vector2& P)
{
	vector2  PA = A - P, PB = B - P, PC = C - P;

	return (cross(PA, PB) > 0 && cross(PB, PC) > 0 && cross(PC, PA) > 0) ||
		(cross(PA, PB) < 0 && cross(PB, PC) < 0 && cross(PC, PA) < 0);
}

std::tuple<float, float, float> Barycentric(const vector4& point1, const vector4& point2, const vector4& point3, const vector2& P)
{
	vector2 A = vector2(point1.x, point1.y), B = vector2(point2.x, point2.y), C = vector2(point3.x, point3.y);

	auto denom = (B.y - C.y) * (A.x - C.x) + (C.x - B.x) * (A.y - C.y);

	// 退化三角形(三点共线): 避免除零产生 NaN/Inf 污染深度与颜色缓冲
	if (std::abs(denom) < 1e-9f)
	{
		return { 1.0f, 0.0f, 0.0f };
	}

	auto alpha = ((B.y - C.y) * (P.x - C.x) + (C.x - B.x) * (P.y - C.y)) / denom;

	auto beta = ((C.y - A.y) * (P.x - C.x) + (A.x - C.x) * (P.y - C.y)) / denom;

	return { alpha, beta, 1 - alpha - beta };
}

vector2 computerUVUseBary(std::tuple<float, float, float> bary, const vector2& uv1, const vector2& uv2, const vector2& uv3)
{
	float alpha = std::get<0>(bary), beta = std::get<1>(bary), gamma = std::get<2>(bary);
	return  alpha * uv1 + beta * uv2 + gamma * uv3;
}

Color Bilin_Phong(const vector2& point, const vector4& point1, const vector4& point2, const vector4& point3, const vector4& world_point1, const vector4& world_point2, const vector4& world_point3, const vector4& world_normal1, const vector4& world_normal2, const vector4& world_normal3, const vector2& uv1, const vector2& uv2, const vector2& uv3, const Light& light, const Camera& camera, const Texture& tex, std::vector<float>& shadowmap)
{
	float i = point.x, j = point.y;
	auto [alpha_raw, beta_raw, gamma_raw] = Barycentric(point1, point2, point3, vector2(i, j));
	auto [alpha1_raw, beta1_raw, gamma1_raw] = Barycentric(point1, point2, point3, vector2(i + 1, j));
	auto [alpha2_raw, beta2_raw, gamma2_raw] = Barycentric(point1, point2, point3, vector2(i, j + 1));

	float Za = point1.w, Zb = point2.w, Zc = point3.w;
	float Z = 1.0f / (alpha_raw / Za + beta_raw / Zb + gamma_raw / Zc);

	auto interpolate_bary = [Za, Zb, Zc, Z](const float& alpha_raw, const float& beta_raw, const float gamma_raw)->std::tuple<float, float, float> {
		float a = (alpha_raw / Za) * Z;
		float b = (beta_raw / Zb) * Z;
		float g = (gamma_raw / Zc) * Z;
		return { a,b,g }; };

	auto [alpha, beta, gamma] = interpolate_bary(alpha_raw, beta_raw, gamma_raw);
	auto [alpha1, beta1, gamma1] = interpolate_bary(alpha1_raw, beta1_raw, gamma1_raw);
	auto [alpha2, beta2, gamma2] = interpolate_bary(alpha2_raw, beta2_raw, gamma2_raw);

	vector4 world_point = (alpha * world_point1 + beta * world_point2 + gamma * world_point3).divideW();
	vector4 normal = (alpha * world_normal1 + beta * world_normal2 + gamma * world_normal3).normalize();

	//shadowmap
	//-----------------
	matrix4x4 light_matrix = LightView_Direction(light);
	vector4 shadowmap_point = light_matrix * world_point;

	int sm_size = (int)std::sqrt(shadowmap.size());
	int sm_x = (int)shadowmap_point.x;
	int sm_y = (int)shadowmap_point.y;
	float attenuation = 1.0f;
	const float bias = 0.005f;
	if (sm_x >= 0 && sm_x < sm_size && sm_y >= 0 && sm_y < sm_size)
	{
		float shadowmap_z = shadowmap[sm_y * sm_size + sm_x];
		if (shadowmap_z - bias > shadowmap_point.z)
		{
			attenuation = 0.5f;
		}
	}
	//-----------------

	vector2 uv = computerUVUseBary({ alpha, beta, gamma }, uv1, uv2, uv3);
	vector2 uadd1v = computerUVUseBary({ alpha1, beta1, gamma1 }, uv1, uv2, uv3);
	vector2 uvadd1 = computerUVUseBary({ alpha2, beta2, gamma2 }, uv1, uv2, uv3);


	float dUdx = uadd1v.x - uv.x, dVdx = uadd1v.y - uv.y;
	float dUdy = uvadd1.x - uv.x, dVdy = uvadd1.y - uv.y;

	Color tex_color = tex.sample_mipmap_Bicubic(uv.x, uv.y, dUdx, dUdy, dVdx, dVdy);
	//Color tex_color = tex.somple_Bilinear(uv.x, uv.y);

	tex_color = tex_color * 1.0 / 255.;

	//amibent
	Color ambient_color = Color(1, 1, 1, 0);
	float ambient_intensity = .3f;
	Color ambient = ambient_color * ambient_intensity;

	//diffuse
	Color diffuse_color = Color(1, 1, 1, 0);
	float r = (light.position - world_point).distancePow2();
	vector4 lightDir = (light.position - world_point).normalize();
	float ndotl = std::max(0.0f, dot(normal.toVector3(), lightDir.toVector3()));

	Color diffuse = diffuse_color * (light.intensity / r) * ndotl;

	//specular
	Color specular_color = Color(1, 1, 1, 0);
	vector4 view_dir =
		(camera.position - world_point).normalize();

	vector4 half_vec = (view_dir + lightDir).normalize();

	float spec_p = 16.0f;

	Color specular = specular_color * (light.intensity / r) * std::pow(std::max(0.0f, dot(normal.toVector3(), half_vec.toVector3())), spec_p);

	Color pixel_color = (ambient + diffuse) * tex_color * attenuation + specular * attenuation;

	return pixel_color;
}

void rasterization_ByWindow(const vector4& point1, const vector4& point2, const vector4& point3, std::vector<uint32_t>& framebuffer, std::vector<float>& depthbuffer, const Texture& tex, const vector2& uv1, const vector2& uv2, const vector2& uv3, const vector4& world_point1, const vector4& world_point2, const vector4& world_point3, const vector4& world_normal1, const vector4& world_normal2, const vector4& world_normal3, const Light& light, const Camera& camera, std::vector<float>& shadowmap, TGAImage& result_image)
{
	float minX = std::floor(std::min(point1.x, std::min(point2.x, point3.x)));
	float minY = std::floor(std::min(point1.y, std::min(point2.y, point3.y)));

	float maxX = std::ceil(std::max(point1.x, std::max(point2.x, point3.x)));
	float maxY = std::ceil(std::max(point1.y, std::max(point2.y, point3.y)));

	const float offset[4][2] = { { -0.25f, -0.25f }, { 0.25f, -0.25f }, {-0.25f,  0.25f }, {0.25f,  0.25f  } };

	for (float i = minX; i <= maxX; ++i)
	{
		for (float j = minY; j <= maxY; ++j)
		{
			if (i < 0 || i >= imagewidth || j < 0 || j >= imageheight)
			{
				continue;
			}
			int vaildSampleCount = 0;
			Color finalColor;
			float minZ = std::numeric_limits<float>::max();

			for (int s = 0; s < 4; ++s)
			{
				if (IsInTriangle(vector2(point1.x, point1.y), vector2(point2.x, point2.y), vector2(point3.x, point3.y), vector2(i + offset[s][0], j + offset[s][1])))
				{
					auto [alpha, beta, gamma] = Barycentric(point1, point2, point3, vector2(i + offset[s][0], j + offset[s][1]));
					++vaildSampleCount;

					float Za = point1.w, Zb = point2.w, Zc = point3.w;
					float Z = 1.0f / (alpha / Za + beta / Zb + gamma / Zc);
					minZ = std::min(Z, minZ);

					Color pixel_color = Bilin_Phong(vector2(i + offset[s][0], j + offset[s][1]), point1, point2, point3, world_point1, world_point2, world_point3, world_normal1, world_normal2, world_normal3, uv1, uv2, uv3, light, camera, tex, shadowmap);

					finalColor = finalColor + Color(pixel_color.r, pixel_color.g, pixel_color.b, pixel_color.a);
				}
			}
			if (vaildSampleCount > 0)
			{
				if (minZ < depthbuffer[j * imagewidth + i])
				{
					finalColor.r = std::clamp(finalColor.r / vaildSampleCount, 0.0f, 1.0f) * 255.0f;
					finalColor.g = std::clamp(finalColor.g / vaildSampleCount, 0.0f, 1.0f) * 255.0f;
					finalColor.b = std::clamp(finalColor.b / vaildSampleCount, 0.0f, 1.0f) * 255.0f;
					finalColor.a = std::clamp(finalColor.a / vaildSampleCount, 0.0f, 1.0f) * 255.0f;

					framebuffer[(imageheight - j) * imagewidth + i] = (255 << 24) | (int(finalColor.r) << 16) | (int(finalColor.g) << 8) | int(finalColor.b);
					result_image.set(i, j, TGAColor(finalColor.b, finalColor.g, finalColor.r, 255));
					depthbuffer[j * imagewidth + i] = minZ;
				}

			}

		}
	}

}

void generateShadowMap(std::vector<float>& shadowmap, TGAImage& shadowmap_image, const matrix4x4& light_matrix, const vector4& point1, const vector4& point2, const vector4& point3)
{
	vector4 point1_inlight = light_matrix * point1;
	vector4 point2_inlight = light_matrix * point2;
	vector4 point3_inlight = light_matrix * point3;

	int shadowmap_size = std::sqrt(shadowmap.size());

	float minX = std::floor(std::min(point1_inlight.x, std::min(point2_inlight.x, point3_inlight.x)));
	float minY = std::floor(std::min(point1_inlight.y, std::min(point2_inlight.y, point3_inlight.y)));

	float maxX = std::ceil(std::max(point1_inlight.x, std::max(point2_inlight.x, point3_inlight.x)));
	float maxY = std::ceil(std::max(point1_inlight.y, std::max(point2_inlight.y, point3_inlight.y)));

	for (float i = minX; i <= maxX; ++i)
	{
		for (float j = minY; j <= maxY; ++j)
		{
			if (i < 0 || i >= shadowmap_size || j < 0 || j >= shadowmap_size) continue;
			if (IsInTriangle(vector2(point1_inlight.x, point1_inlight.y), vector2(point2_inlight.x, point2_inlight.y), vector2(point3_inlight.x, point3_inlight.y), vector2(i, j)))
			{
				auto [alpha, beta, gamma] = Barycentric(point1_inlight, point2_inlight, point3_inlight, vector2(i, j));
				float z = alpha * point1_inlight.z + beta * point2_inlight.z + gamma * point3_inlight.z;

				if (z > shadowmap[j * shadowmap_size + i])
				{
					shadowmap[j * shadowmap_size + i] = z;


					shadowmap_image.set(i, j, TGAColor(z * 255, z * 255, z * 255, 255));

				}
			}

		}
	}

}

#endif // !DRAW_H


