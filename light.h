#pragma once
#ifndef LIGHT_H
#define LIGHT_H

#include "tgaimage.h"
#include "vector.h"


class Light
{
public:
	Light() :position(0, 3, 0, 1), color(255, 255, 255, 255), intensity(10) {}
	Light(const vector4& _pos, const TGAColor& _col, const float& inten) : position(_pos), color(_col), intensity(inten) {}

public:
	vector4 position;
	TGAColor color;
	float intensity;
};
#endif // !
