#pragma once
#ifndef CAMERA_H
#define CAMERA_H

#include "matrix.h"
#include "vector.h"


class Camera
{
public:
	Camera() : position(vector4(0, 0, 0, 1)), lookat(vector4(0, 0, -1, 1)), updirection(vector4(0, 1, 0, 0)) {}

	Camera(const vector4& _position, const vector4& _lookat, const vector4& _updirection) : position(_position), lookat(_lookat), updirection(_updirection) {}


	matrix4x4 lookatmatrix() const;


public:
	vector4 position;
	vector4 lookat;
	vector4 updirection;
};

#endif