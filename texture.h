#pragma once
#include<iostream>
#include <string>
#include <vector>

class Color {
public:
	Color() :r(0), g(0), b(0), a(0) {}
	Color(const float& _r, const float& _g, const float& _b, const float& _a) :r(_r), g(_g), b(_b), a(_a) {}
	Color(const Color& lhs) :r(lhs.r), g(lhs.g), b(lhs.b), a(lhs.a) {}
	Color& operator=(const Color& lhs)
	{
		r = lhs.r;
		g = lhs.g;
		b = lhs.b;
		return *this;
	}
public:
	float r, g, b, a;
};

class Texture {
public:
	Texture() : width(0), height(0), channels(0), data(nullptr) {}
	~Texture() { release(); }

	bool load(const std::string& filename);
	void release();

	void generateMinimaps();

	Color sample(float u, float v) const;
	Color sample(float u, float v, bool repeat) const;


	Color somple_Nearest(float, float) const;
	Color somple_Bilinear(float, float) const;
	Color sample_mipmap_Bicubic(float u, float v, float dUdx, float dUdy, float dVdx, float dVdy) const;

	int getWidth() const { return width; }
	int getHeight() const { return height; }

private:
	float computeMipLevel(float dUdx, float dUdy, float dVdx, float dVdy) const;
	Color sampleMipWithLevel(float u, float v, int level, bool repeat) const;

private:
	int width, height, channels;
	std::shared_ptr<unsigned char[]> data;

	struct MipLevel {
		int width_mipmap, height_mipmap;
		std::shared_ptr<unsigned char[]> mipmap_data;
		MipLevel() : width_mipmap(0), height_mipmap(0), mipmap_data(nullptr) {}
		~MipLevel() { mipmap_data = nullptr; }
	};
	std::vector<MipLevel> mipmaps;
	int mipmapLevels;
};

inline Color operator+(const Color& lhs, const Color& rhs)
{
	return Color(lhs.r + rhs.r, lhs.g + rhs.g, lhs.b + rhs.b, lhs.a + rhs.a);
}

inline Color operator*(const Color& lhs, const float& rhs)
{
	return Color(lhs.r * rhs, lhs.g * rhs, lhs.b * rhs, lhs.a * rhs);
}

inline Color operator*(const float& lhs, const Color& rhs)
{
	return rhs * lhs;
}

inline Color operator*(const Color& lhs, const Color& rhs)
{
	return Color(lhs.r * rhs.r, lhs.g * rhs.g, lhs.b * rhs.b, lhs.a * rhs.a);
}

inline Color operator/(const Color& lhs, const float& rhs)
{
	return lhs * (1.0f / rhs);
}

inline std::ostream& operator<<(std::ostream& os, const Color& lhs)
{
	os << lhs.r << " " << lhs.g << " " << lhs.b << " " << lhs.a;
	return os;
}
