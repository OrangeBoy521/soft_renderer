#pragma once
#include <cstdint>
#include <fstream>
#include <vector>

#pragma pack(push,1)
struct TGAHeader {
	std::uint8_t  idlength = 0;
	std::uint8_t  colormaptype = 0;
	std::uint8_t  datatypecode = 0;
	std::uint16_t colormaporigin = 0;
	std::uint16_t colormaplength = 0;
	std::uint8_t  colormapdepth = 0;
	std::uint16_t x_origin = 0;
	std::uint16_t y_origin = 0;
	std::uint16_t width = 0;
	std::uint16_t height = 0;
	std::uint8_t  bitsperpixel = 0;
	std::uint8_t  imagedescriptor = 0;
};
#pragma pack(pop)

struct TGAColor {
	constexpr TGAColor() {}
	constexpr	TGAColor(const uint8_t& _b, const uint8_t& _g, const uint8_t& _r, const uint8_t& _a, const std::uint8_t& _bytespp = 4) {
		bgra[0] = _b;
		bgra[1] = _g;
		bgra[2] = _r;
		bgra[3] = _a;
		bytespp = _bytespp;
	}
	std::uint8_t bgra[4] = { 0,0,0,0 };
	std::uint8_t bytespp = 4;
	std::uint8_t& operator[](const int i) { return bgra[i]; }
	const std::uint8_t& operator[](const int i) const { return bgra[i]; }
};

inline TGAColor operator+(const TGAColor& lhs, const TGAColor& rhs)
{
	return TGAColor(lhs.bgra[0] + rhs.bgra[0], lhs.bgra[1] + rhs.bgra[1], lhs.bgra[2] + rhs.bgra[2], lhs.bgra[3] + rhs.bgra[3]);
}

inline TGAColor operator*(const TGAColor& lhs, const float& rhs)
{
	return TGAColor(lhs.bgra[0] * rhs, lhs.bgra[1] * rhs, lhs.bgra[2] * rhs, lhs.bgra[3] * rhs);
}

inline TGAColor operator*(const float& lhs, const TGAColor& rhs)
{
	return rhs * lhs;
}

struct TGAImage {
	enum Format { GRAYSCALE = 1, RGB = 3, RGBA = 4 };
	TGAImage() = default;
	TGAImage(const int w, const int h, const int bpp, TGAColor c = {});
	bool  read_tga_file(const std::string filename);
	bool write_tga_file(const std::string filename, const bool vflip = true, const bool rle = true) const;
	void flip_horizontally();
	void flip_vertically();
	TGAColor get(const int x, const int y) const;
	void set(const int x, const int y, const TGAColor& c);
	int width()  const;
	int height() const;
private:
	bool   load_rle_data(std::ifstream& in);
	bool unload_rle_data(std::ofstream& out) const;
	int w = 0, h = 0;
	std::uint8_t bpp = 0;
	std::vector<std::uint8_t> data = {};
};
