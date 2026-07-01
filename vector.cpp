#include "vector.h"

vector2 vector2::normalize()
{
	float length = std::sqrt(x * x + y * y);
	if (length > 0.0f)
	{
		x /= length;
		y /= length;
	}
	return *this;
}

vector3& vector3::normalize()
{
	float length = std::sqrt(x * x + y * y + z * z);
	if (length > 0.0f)
	{
		x /= length;
		y /= length;
		z /= length;
	}
	return *this;
}

float vector3::distance() const
{
	return std::sqrt(x * x + y * y + z * z);
}

vector4& vector4::divideW()
{
	if (w > 0.0f)
	{
		x /= w;
		y /= w;
		z /= w;
	}
	w = 1.;
	return *this;
}

vector4& vector4::normalize()
{
	float length = std::sqrt(x * x + y * y + z * z);
	if (length > 0.0f)
	{
		x /= length;
		y /= length;
		z /= length;
	}
	w = 0.;
	return *this;
}

float vector4::distance() const
{
	return std::sqrt(x * x + y * y + z * z);
}

float vector4::distancePow2() const
{
	return x * x + y * y + z * z;
}

vector2 normalize(const vector2& lhs)
{
	float length = std::sqrt(lhs.x * lhs.x + lhs.y * lhs.y);
	vector2 result;
	if (length > 0.0f)
	{
		result = vector2(lhs.x / length, lhs.y / length);

	}
	return result;
}

vector3 normalize(const vector3& lhs)
{
	float length = std::sqrt(lhs.x * lhs.x + lhs.y * lhs.y + lhs.z * lhs.z);
	vector3 result;
	if (length > 0.0f)
	{
		result = vector3(lhs.x / length, lhs.y / length, lhs.z / length);

	}
	return result;
}

vector4 normalize(const vector4& lhs)
{
	float length = sqrt(lhs.x * lhs.x + lhs.y * lhs.y + lhs.z * lhs.z);
	vector4 result;
	if (length > 0.0f)
	{
		result = vector4(lhs.x / length, lhs.y / length, lhs.z / length, 0.);

	}
	return result;
}

