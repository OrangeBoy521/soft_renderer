#pragma once
#ifndef VECTOR_H
#define VECTOR_H

#include <cmath>
#include<iostream>

class vector2
{
public:
	vector2() : x(0), y(0) {}
	vector2(float _x, float _y) : x(_x), y(_y) {}
	vector2(const vector2& rhs) : x(rhs.x), y(rhs.y) {}
	vector2& operator=(const vector2& rhs) {
		x = rhs.x;
		y = rhs.y;
		return *this;
	}

	float& operator[](int i) { return i == 0 ? x : y; }
	const float& operator[](int i) const { return i == 0 ? x : y; }

	vector2 normalize();

public:
	float x, y;
};

class vector4;

class vector3
{
public:
	vector3() :x(0), y(0), z(0) {}
	vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
	vector3(const vector3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
	vector3& operator=(const vector3& rhs) {
		x = rhs.x;
		y = rhs.y;
		z = rhs.z;
		return *this;
	}

	float& operator[](int i) { return i == 0 ? x : i == 1 ? y : z; }
	const float& operator[](int i) const { return i == 0 ? x : i == 1 ? y : z; }

	vector3 operator-() const
	{
		return vector3(-x, -y, -z);
	}

	inline vector3& operator*=(const float& rhs);


	vector4 toVector4Point() const;

	vector4 toVector4Vector() const;

	vector3& normalize();

	float distance() const;


public:
	float x, y, z;
};

class vector4
{
public:
	vector4() :x(0), y(0), z(0), w(0) {}
	vector4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
	vector4(const vector4& rhs) : x(rhs.x), y(rhs.y), z(rhs.z), w(rhs.w) {}
	vector4& operator=(const vector4& rhs) {
		x = rhs.x;
		y = rhs.y;
		z = rhs.z;
		w = rhs.w;
		return *this;
	}

	float& operator[](int i) { if (i == 0) { return x; } else { return i == 1 ? y : i == 2 ? z : w; } }
	const float& operator[](int i) const { if (i == 0) { return x; } else { return i == 1 ? y : i == 2 ? z : w; } }

	vector4 operator-() const
	{
		return vector4(-x, -y, -z, -w);
	}

	inline vector4& operator*=(const float& rhs);
	inline vector4& operator/=(const float& rhs);


	vector3 toVector3() const;

	vector4& divideW();

	vector4& normalize();
	float distance() const;

	float distancePow2() const;

public:
	float x, y, z, w;
};

inline vector2 operator*(const vector2& lhs, const float& rhs)
{
	return vector2(lhs.x * rhs, lhs.y * rhs);
}

inline vector2 operator+(const vector2& lhs, const vector2& rhs)
{
	return vector2(lhs.x + rhs.x, lhs.y + rhs.y);
}

inline vector2 operator*(const float& lhs, const vector2& rhs)
{
	return rhs * lhs;
}

inline vector3 operator+(const vector3& lhs, const vector3& rhs)
{
	return vector3(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z);
}

inline vector3 operator*(const vector3& lhs, const float& rhs)
{
	return vector3(lhs.x * rhs, lhs.y * rhs, lhs.z * rhs);
}

inline vector3 operator*(const float& lhs, const vector3& rhs)
{
	return rhs * lhs;
}

inline vector4 operator*(const vector4& lhs, const float& rhs)
{
	return vector4(lhs.x * rhs, lhs.y * rhs, lhs.z * rhs, lhs.w * rhs);
}

inline vector4 operator*(const float& lhs, const vector4& rhs)
{
	return rhs * lhs;
}

inline vector3& vector3::operator*=(const float& rhs)
{
	{
		return *this = *this * rhs;
	}
}

inline vector4 vector3::toVector4Point() const { return vector4(x, y, z, 1); }

inline vector4 vector3::toVector4Vector() const { return vector4(x, y, z, 0); }

inline vector4& vector4::operator*=(const float& rhs)
{
	return *this = *this * rhs;
}

inline vector4& vector4::operator/=(const float& rhs)
{
	return *this *= (1. / rhs);
}

inline vector3 vector4::toVector3() const { return vector3(x, y, z); }


inline vector2 operator-(const vector2& lhs, const vector2& rhs)
{
	return vector2(lhs.x - rhs.x, lhs.y - rhs.y);
}

inline float cross(const vector2& lhs, const vector2& rhs)
{
	return lhs.x * rhs.y - lhs.y * rhs.x;
}

inline vector3 operator-(const vector3& lhs, const vector3& rhs)
{
	return vector3(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
}



inline vector3 cross(const vector3& lhs, const vector3& rhs)
{
	return vector3(lhs.y * rhs.z - lhs.z * rhs.y, lhs.z * rhs.x - lhs.x * rhs.z, lhs.x * rhs.y - lhs.y * rhs.x);
}

inline vector4 cross(const vector4& lhs, const vector4& rhs)
{
	return cross(lhs.toVector3(), rhs.toVector3()).toVector4Vector();
}

inline vector4 operator-(const vector4& lhs, const vector4& rhs)
{
	return vector4(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z, lhs.w - rhs.w);
}

inline vector4 operator+(const vector4& lhs, const vector4& rhs)
{
	return vector4(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z, lhs.w + rhs.w);
}

inline float dot(const vector3& lhs, const vector3& rhs)
{
	return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
}

inline std::ostream& operator<<(std::ostream& os, const vector3& lhs)
{
	os << "(" << lhs.x << "," << lhs.y << "," << lhs.z << ")";
	return os;
}

inline std::ostream& operator<<(std::ostream& os, const vector4& lhs)
{
	os << "(" << lhs.x << "," << lhs.y << "," << lhs.z << "," << lhs.w << ")";
	return os;
}



vector2 normalize(const vector2& lhs);

vector3 normalize(const vector3&);

vector4 normalize(const vector4&);
#endif // !
