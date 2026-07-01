#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "Texture.h"
#include "tgaimage.h"
#include <algorithm>
#include <iostream>

bool Texture::load(const std::string& filename) {
	release();

	// stb_image 自动处理 PNG/JPG/BMP/TGA
	unsigned char* raw_data = stbi_load(filename.c_str(), &width, &height, &channels, 0);
	data = std::shared_ptr<unsigned char[]>(raw_data, stbi_image_free);

	if (!data) {
		std::cout << "Failure to load the texture" << filename.c_str() << std::endl;
		return false;
	}

	std::cout << "Success to load the texture:" << filename.c_str() << " " << width << " " << height << " " << channels << std::endl;

	generateMinimaps();
	return true;
}

void Texture::release() {
	if (data) {
		data = nullptr;
		width = height = channels = 0;
	}

	mipmaps.clear();
	mipmapLevels = 0;
}

void Texture::generateMinimaps()
{
	if (!data)
	{
		return;
	}

	// 清除旧的mipmap
	mipmaps.clear();

	// 添加原始纹理作为第0级
	MipLevel level0;
	level0.width_mipmap = width;
	level0.height_mipmap = height;
	unsigned char* raw_data = new unsigned char[width * height * channels];
	level0.mipmap_data.reset(raw_data, std::default_delete<unsigned char[]>());
	for (int y = 0; y < height; y++) {
		memcpy(
			raw_data + y * width * channels,
			data.get() + (height - 1 - y) * width * channels,
			width * channels
		);
	}
	mipmaps.push_back(level0);


	// 生成后续mip层级
	int w = width;
	int h = height;
	int bpp = (channels == 4) ? 4 : 3;


	int i = 1;
	while (w > 1 || h > 1) {
		int newW = std::max(1, w / 2);
		int newH = std::max(1, h / 2);

		MipLevel level;
		level.width_mipmap = newW;
		level.height_mipmap = newH;
		unsigned char* raw_data = new unsigned char[newW * newH * channels];
		level.mipmap_data.reset(raw_data, std::default_delete<unsigned char[]>());

		TGAImage mipmap_image(newW, newH, TGAImage::RGB);

		// 使用双线性滤波降采样
		for (int y = 0; y < newH; y++) {
			for (int x = 0; x < newW; x++) {
				float u = (float)(x + 0.5f) / newW;
				float v = (float)(y + 0.5f) / newH;

				//在原始纹理上采样
				Color color = somple_Bilinear(u, v);

				int idx = (y * newW + x) * bpp;
				level.mipmap_data[idx] = (unsigned char)std::min(255.0f, std::max(0.0f, color.r));
				level.mipmap_data[idx + 1] = (unsigned char)std::min(255.0f, std::max(0.0f, color.g));
				level.mipmap_data[idx + 2] = (unsigned char)std::min(255.0f, std::max(0.0f, color.b));
				if (channels == 4) {
					level.mipmap_data[idx + 3] = (unsigned char)std::min(255.0f, std::max(0.0f, color.a));
				}
				mipmap_image.set(x, y, TGAColor(color.b, color.g, color.r, 255));
			}
		}

		mipmap_image.write_tga_file("minimap" + std::to_string(i++) + ".tga");
		mipmaps.push_back(level);
		w = newW;
		h = newH;
	}

	mipmapLevels = mipmaps.size();
	std::cout << "Generated " << mipmapLevels << " mipmap levels" << std::endl;
}

// 默认 repeat 模式
Color Texture::sample(float u, float v) const {
	return sample(u, v, true);
}

Color Texture::sample(float u, float v, bool repeat) const {
	if (!data) return { 255, 0, 255, 255 };

	v = 1. - v;

	// 1. 绝对的防越界 UV 锁定 (不管 repeat 是什么，保证 0-1 之间)
	u = std::max(0.0f, std::min(1.0f, u));
	v = std::max(0.0f, std::min(1.0f, v));

	// 2. 映射到 2048*2048 纹理的真实像素
	float x = u * (width - 1);
	float y = v * (height - 1);

	// 3. 获取四个邻近像素的整数坐标（使用绝对防御的边界限制）
	int x0 = static_cast<int>(x);
	int y0 = static_cast<int>(y);
	// 使用 std::min 保证 x1 绝对不会越界
	int x1 = std::min(x0 + 1, width - 1);
	int y1 = std::min(y0 + 1, height - 1);

	// 4. 权重计算
	float fx = x - x0;
	float fy = y - y0;

	// 5. 计算字节偏移量
	int bpp = (channels == 4) ? 4 : 3; // 强制确保 bpp 是 3 或 4
	int idx00 = (y0 * width + x0) * bpp;
	int idx10 = (y0 * width + x1) * bpp;
	int idx01 = (y1 * width + x0) * bpp;
	int idx11 = (y1 * width + x1) * bpp;

	// 6. 强力读取并混合
	Color color;
	float w00 = (1 - fx) * (1 - fy);
	float w10 = fx * (1 - fy);
	float w01 = (1 - fx) * fy;
	float w11 = fx * fy;

	color.r = data[idx00] * w00 + data[idx10] * w10 + data[idx01] * w01 + data[idx11] * w11;
	color.g = data[idx00 + 1] * w00 + data[idx10 + 1] * w10 + data[idx01 + 1] * w01 + data[idx11 + 1] * w11;
	color.b = data[idx00 + 2] * w00 + data[idx10 + 2] * w10 + data[idx01 + 2] * w01 + data[idx11 + 2] * w11;
	if (channels == 4) {
		color.b = data[idx00 + 3] * w00 + data[idx10 + 3] * w10 + data[idx01 + 3] * w01 + data[idx11 + 3] * w11;
	}
	else { color.a = 255; }

	return color;
}

Color Texture::somple_Nearest(float u, float v) const
{
	if (!data)
	{
		return { 255, 0, 255, 255 };
	}

	v = 1. - v;

	// 1. 绝对的防越界 UV 锁定 (不管 repeat 是什么，保证 0-1 之间)
	u = std::max(0.0f, std::min(1.0f, u));
	v = std::max(0.0f, std::min(1.0f, v));

	// 2. 映射到 2048*2048 纹理的真实像素
	float x = u * (width - 1);
	float y = v * (height - 1);

	// 3. 获取四个邻近像素的整数坐标（使用绝对防御的边界限制）
	int x0 = static_cast<int>(x);
	int y0 = static_cast<int>(y);

	Color color;
	int bpp = (channels == 4) ? 4 : 3; // 强制确保 bpp 是 3 或 4
	int index = (y0 * width + x0) * bpp;
	color.r = data[index];
	color.g = data[index + 1];
	color.b = data[index + 2];
	if (channels == 4) {
		color.a = data[index + 3];
	}
	else { color.a = 255; }


	return color;
}

Color Texture::somple_Bilinear(float u, float v) const
{
	if (!data)
	{
		return { 255, 0, 255, 255 };
	}

	v = 1. - v;

	// 1. 绝对的防越界 UV 锁定 (不管 repeat 是什么，保证 0-1 之间)
	u = std::max(0.0f, std::min(1.0f, u));
	v = std::max(0.0f, std::min(1.0f, v));

	// 2. 映射到 2048*2048 纹理的真实像素
	float x = u * (width - 1);
	float y = v * (height - 1);

	// 3. 获取四个邻近像素的整数坐标（使用绝对防御的边界限制）
	int x0 = static_cast<int>(x);
	int y0 = static_cast<int>(y);
	// 使用 std::min 保证 x1 绝对不会越界
	int x1 = std::min(x0 + 1, width - 1);
	int y1 = std::min(y0 + 1, height - 1);

	// 4. 权重计算
	float fx = x - x0;
	float fy = y - y0;

	// 5. 计算字节偏移量
	int bpp = (channels == 4) ? 4 : 3; // 强制确保 bpp 是 3 或 4
	int idx00 = (y0 * width + x0) * bpp;
	int idx10 = (y0 * width + x1) * bpp;
	int idx01 = (y1 * width + x0) * bpp;
	int idx11 = (y1 * width + x1) * bpp;

	// 6. 强力读取并混合
	Color color;
	Color lerp1_Color, lerp2_Color;

	lerp1_Color.r = data[idx00] * (1.0f - fx) + data[idx10] * fx;
	lerp1_Color.g = data[idx00 + 1] * (1.0f - fx) + data[idx10 + 1] * fx;
	lerp1_Color.b = data[idx00 + 2] * (1.0f - fx) + data[idx10 + 2] * fx;
	if (bpp == 4)
	{
		lerp1_Color.a = data[idx00 + 3] * (1.0f - fx) + data[idx10 + 3] * fx;
	}


	lerp2_Color.r = data[idx01] * (1.0f - fx) + data[idx11] * fx;
	lerp2_Color.g = data[idx01 + 1] * (1.0f - fx) + data[idx11 + 1] * fx;
	lerp2_Color.b = data[idx01 + 2] * (1.0f - fx) + data[idx11 + 2] * fx;
	if (bpp == 4)
	{
		lerp2_Color.a = data[idx01 + 3] * (1.0f - fx) + data[idx11 + 3] * fx;
	}


	color.r = lerp1_Color.r * (1.0f - fy) + lerp2_Color.r * fy;
	color.g = lerp1_Color.g * (1.0f - fy) + lerp2_Color.g * fy;
	color.b = lerp1_Color.b * (1.0f - fy) + lerp2_Color.b * fy;
	if (bpp == 4)
	{
		color.a = lerp1_Color.a * (1.0f - fy) + lerp2_Color.a * fy;
	}

	return color;
}

float Texture::computeMipLevel(float dUdx, float dUdy, float dVdx, float dVdy) const {
	// 计算UV对屏幕像素的偏导数的范数
	float dX_texel = std::sqrt(dUdx * dUdx + dVdx * dVdx);
	float dY_texel = std::sqrt(dUdy * dUdy + dVdy * dVdy);

	dX_texel *= width;
	dY_texel *= height;

	float L = std::max(dX_texel, dY_texel);

	float mipLevel = std::log2(std::max(1.0f, L));

	mipLevel = std::max(0.0f, std::min((float)(mipmapLevels - 1), mipLevel));

	return mipLevel;
}

Color Texture::sampleMipWithLevel(float u, float v, int level, bool repeat) const {
	if (level >= mipmapLevels) {
		level = mipmapLevels - 1;
	}

	const MipLevel& mip = mipmaps[level];
	float w = mip.width_mipmap;
	float h = mip.height_mipmap;

	// 转换到像素坐标
	float x = u * (w - 1);
	float y = v * (h - 1);

	// 双线性插值
	int x0 = static_cast<int>(x);
	int y0 = static_cast<int>(y);
	int x1 = std::min(x0 + 1, mip.width_mipmap - 1);
	int y1 = std::min(y0 + 1, mip.height_mipmap - 1);

	float fx = x - x0;
	float fy = y - y0;

	int bpp = (channels == 4) ? 4 : 3;
	int idx00 = (y0 * mip.width_mipmap + x0) * bpp;
	int idx10 = (y0 * mip.width_mipmap + x1) * bpp;
	int idx01 = (y1 * mip.width_mipmap + x0) * bpp;
	int idx11 = (y1 * mip.width_mipmap + x1) * bpp;

	Color color;
	Color lerp1_Color, lerp2_Color;

	lerp1_Color.r = mip.mipmap_data[idx00] * (1.0f - fx) + mip.mipmap_data[idx10] * fx;
	lerp1_Color.g = mip.mipmap_data[idx00 + 1] * (1.0f - fx) + mip.mipmap_data[idx10 + 1] * fx;
	lerp1_Color.b = mip.mipmap_data[idx00 + 2] * (1.0f - fx) + mip.mipmap_data[idx10 + 2] * fx;
	if (bpp == 4)
	{
		lerp1_Color.a = mip.mipmap_data[idx00 + 3] * (1.0f - fx) + mip.mipmap_data[idx10 + 3] * fx;
	}


	lerp2_Color.r = mip.mipmap_data[idx01] * (1.0f - fx) + mip.mipmap_data[idx11] * fx;
	lerp2_Color.g = mip.mipmap_data[idx01 + 1] * (1.0f - fx) + mip.mipmap_data[idx11 + 1] * fx;
	lerp2_Color.b = mip.mipmap_data[idx01 + 2] * (1.0f - fx) + mip.mipmap_data[idx11 + 2] * fx;
	if (bpp == 4)
	{
		lerp2_Color.a = mip.mipmap_data[idx01 + 3] * (1.0f - fx) + mip.mipmap_data[idx11 + 3] * fx;
	}


	color.r = lerp1_Color.r * (1.0f - fy) + lerp2_Color.r * fy;
	color.g = lerp1_Color.g * (1.0f - fy) + lerp2_Color.g * fy;
	color.b = lerp1_Color.b * (1.0f - fy) + lerp2_Color.b * fy;
	if (bpp == 4)
	{
		color.a = lerp1_Color.a * (1.0f - fy) + lerp2_Color.a * fy;
	}

	return color;
}

// 带mipmap的采样函数
Color Texture::sample_mipmap_Bicubic(float u, float v, float dUdx, float dUdy, float dVdx, float dVdy) const {
	if (!data)
	{
		return { 255, 0, 255, 255 };
	}

	// 限制UV范围
	u = std::max(0.0f, std::min(1.0f, u));
	v = std::max(0.0f, std::min(1.0f, v));

	// 计算mip层级
	float mipLevel = computeMipLevel(dUdx, dUdy, dVdx, dVdy);

	// 如果mipmap未生成，使用原始纹理
	if (mipmapLevels == 0) {
		return somple_Bilinear(u, v);
	}

	// 线性插值两个mip层级
	int level0 = static_cast<int>(mipLevel);
	int level1 = std::min(level0 + 1, mipmapLevels - 1);
	float blend = mipLevel - level0;

	Color color0 = sampleMipWithLevel(u, v, level0, true);
	Color color1 = sampleMipWithLevel(u, v, level1, true);

	return color0 * (1.0f - blend) + color1 * blend;
}
