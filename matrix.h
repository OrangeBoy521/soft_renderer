#pragma once
#ifndef MATRIX_H
#define MATRIX_H


#include <cmath>
#include <iostream>

#include "light.h"
#include "vector.h"


class matrix3x3
{
public:
	matrix3x3() {
		for (int i = 0; i < 3; ++i)
		{
			m[i] = vector3(0, 0, 0);
		}
		m[0][0] = 1;
		m[1][1] = 1;
		m[2][2] = 1;
	}

	matrix3x3(const matrix3x3& rhs) {
		for (int i = 0; i < 3; ++i)
		{
			m[i] = rhs.m[i];
		}
	}

	matrix3x3& operator=(const matrix3x3& rhs) {
		for (int i = 0; i < 3; ++i)
		{
			m[i] = rhs.m[i];
		}
		return *this;
	}

	vector3& operator[](const int& i) { return m[i]; }
	const vector3& operator[](const int& i) const { return m[i]; }

private:
	vector3 m[3];
};


class matrix4x4
{
public:
	matrix4x4() {
		for (int i = 0; i < 4; ++i)
		{
			m[i] = vector4(0, 0, 0, 0);
		}

		m[0][0] = 1;
		m[1][1] = 1;
		m[2][2] = 1;
		m[3][3] = 1;
	}

	matrix4x4(const matrix4x4& rhs) {
		for (int i = 0; i < 4; ++i)
		{
			m[i] = rhs.m[i];
		}
	}

	matrix4x4& operator=(const matrix4x4& rhs) {
		for (int i = 0; i < 4; ++i)
		{
			m[i] = rhs.m[i];
		}
		return *this;
	}

	vector4& operator[](const int& i) { return m[i]; }
	const vector4& operator[](const int& i) const { return m[i]; }

	matrix4x4 inverse() const;
	matrix4x4 transpose() const;
private:
	vector4 m[4];
};

vector4 operator*(const matrix4x4& lhs, const vector4& rhs);

matrix3x3 operator*(const matrix3x3& lhs, const matrix3x3& rhs);

matrix4x4 operator*(const matrix4x4& lhs, const matrix4x4& rhs);

matrix4x4 Scale(const float& sx, const float& sy, const float& sz);

matrix4x4 Translation(const float& tx, const float& ty, const float& tz);

matrix4x4 RotateX(const float& angle);

matrix4x4 RotateY(const float& angle);

matrix4x4 RotateZ(const float& angle);

matrix4x4 Perspective(const float& fov, const float& aspect, const float&, const float&);

matrix4x4 Viewport(const int& width, const int& height);

matrix4x4 LightView_Direction(const Light& light);

std::ostream& operator<<(std::ostream& os, const matrix4x4& m);

#endif // !
