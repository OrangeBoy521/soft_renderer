#include "light.h"
#include "matrix.h"
#include <numbers>
constexpr float PI = std::numbers::pi_v<float>;
extern const int shadowmap_size;

vector4 operator*(const matrix4x4& lhs, const vector4& rhs)
{
	return vector4(
		lhs[0][0] * rhs[0] + lhs[0][1] * rhs[1] + lhs[0][2] * rhs[2] + lhs[0][3] * rhs[3],
		lhs[1][0] * rhs[0] + lhs[1][1] * rhs[1] + lhs[1][2] * rhs[2] + lhs[1][3] * rhs[3],
		lhs[2][0] * rhs[0] + lhs[2][1] * rhs[1] + lhs[2][2] * rhs[2] + lhs[2][3] * rhs[3],
		lhs[3][0] * rhs[0] + lhs[3][1] * rhs[1] + lhs[3][2] * rhs[2] + lhs[3][3] * rhs[3]
	);
}

matrix3x3 operator*(const matrix3x3& lhs, const matrix3x3& rhs) {
	matrix3x3 result;
	for (int i = 0; i < 3; ++i) {
		for (int j = 0; j < 3; ++j) {
			result[i][j] = lhs[i][0] * rhs[0][j]
				+ lhs[i][1] * rhs[1][j]
				+ lhs[i][2] * rhs[2][j];
		}
	}
	return result;
}

matrix4x4 operator*(const matrix4x4& lhs, const matrix4x4& rhs) {
	matrix4x4 result;
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			result[i][j] = lhs[i][0] * rhs[0][j]
				+ lhs[i][1] * rhs[1][j]
				+ lhs[i][2] * rhs[2][j]
				+ lhs[i][3] * rhs[3][j];
		}
	}
	return result;
}


matrix4x4 Scale(const float& sx, const float& sy, const float& sz)
{
	matrix4x4 scale;
	scale[0][0] = sx;
	scale[1][1] = sy;
	scale[2][2] = sz;
	scale[3][3] = 1.0f;
	return scale;
}

matrix4x4 Translation(const float& tx, const float& ty, const float& tz)
{
	matrix4x4 translation;
	translation[0][3] = tx;
	translation[1][3] = ty;
	translation[2][3] = tz;
	return translation;
}

matrix4x4 RotateX(const float& angle)
{
	matrix4x4 RotateX;
	float angle_p = angle * 3.1415926 / 180.0;
	float sina = std::sin(angle_p);
	float cosa = std::cos(angle_p);
	RotateX[1][1] = cosa;
	RotateX[1][2] = -sina;
	RotateX[2][1] = sina;
	RotateX[2][2] = cosa;
	return RotateX;
}


matrix4x4 RotateY(const float& angle)
{
	matrix4x4 RotateY;
	float angle_p = angle * 3.1415926 / 180.0;
	float sina = std::sin(angle_p);
	float cosa = std::cos(angle_p);
	RotateY[0][0] = cosa;
	RotateY[0][2] = sina;
	RotateY[2][0] = -sina;
	RotateY[2][2] = cosa;
	return RotateY;
}

matrix4x4 RotateZ(const float& angle)
{
	matrix4x4 RotateZ;
	float angle_p = angle * 3.1415926 / 180.0;
	float sina = std::sin(angle_p);
	float cosa = std::cos(angle_p);
	RotateZ[0][0] = cosa;
	RotateZ[0][1] = -sina;
	RotateZ[1][0] = sina;
	RotateZ[1][1] = cosa;
	return RotateZ;
}

matrix4x4 Perspective(const float& fov, const float& aspect, const float& near, const float& far)
{
	float angle_fov = fov * PI / 180.0;
	float top = std::tan(angle_fov / 2) * near;
	float right = top * aspect;
	float left = -right, bottom = -top;

	matrix4x4 persective;

	persective[0][0] = near;
	persective[1][1] = near;
	persective[2][2] = near + far;
	persective[2][3] = -near * far;
	persective[3] = vector4(0, 0, 1, 0);

	matrix4x4 orthographic_tranlation, orthographic_scale;
	orthographic_tranlation[0][3] = -(right + left) / 2;
	orthographic_tranlation[1][3] = -(top + bottom) / 2;
	orthographic_tranlation[2][3] = -(near + far) / 2;


	orthographic_scale[0][0] = 2 / (right - left);
	orthographic_scale[1][1] = 2 / (top - bottom);
	orthographic_scale[2][2] = 2 / (near - far);


	return orthographic_scale * orthographic_tranlation * persective;
}

matrix4x4 Viewport(const int& width, const int& height)
{
	matrix4x4 viewport;

	viewport[0][0] = width / 2.0f;
	viewport[1][1] = height / 2.0f;
	viewport[0][3] = width / 2.0f;
	viewport[1][3] = height / 2.0f;

	return viewport;
}

matrix4x4 LightView_Direction(const Light& light)
{
	vector3 light_position = light.position.toVector3();
	vector3 lookat_target(0, 0, -2);
	vector3 up(0, 1, 0);

	vector3 z_axis = normalize(lookat_target - light_position);
	vector3 x_axis = cross(up, z_axis).normalize();
	vector3 y_axis = cross(z_axis, x_axis);

	// 光源 view 矩阵: 旋转 + 平移到光源原点 (原实现缺少平移, 导致阴影图 x/y 错位)
	matrix4x4 light_view;
	light_view[0] = vector4(x_axis.x, x_axis.y, x_axis.z, -dot(x_axis, light_position));
	light_view[1] = vector4(y_axis.x, y_axis.y, y_axis.z, -dot(y_axis, light_position));
	light_view[2] = vector4(-z_axis.x, -z_axis.y, -z_axis.z, dot(z_axis, light_position));
	light_view[3] = vector4(0, 0, 0, 1);

	// 正交投影
	matrix4x4 ortho_translate, ortho_scale;
	float left = -5.0f, right = 5.0f, bottom = -5.0f, top = 5.0f, near = 0.5f, far = -20.0f;
	ortho_translate[0][3] = -(right + left) / 2;
	ortho_translate[1][3] = -(top + bottom) / 2;
	ortho_translate[2][3] = -(near + far) / 2;

	ortho_scale[0][0] = 2.0f / (right - left);
	ortho_scale[1][1] = 2.0f / (top - bottom);
	ortho_scale[2][2] = 2.0f / (near - far);

	matrix4x4 NDC_to_shadowmap;
	NDC_to_shadowmap[0][0] = shadowmap_size / 2.0f;
	NDC_to_shadowmap[1][1] = shadowmap_size / 2.0f;
	NDC_to_shadowmap[0][3] = shadowmap_size / 2.0f;
	NDC_to_shadowmap[1][3] = shadowmap_size / 2.0f;

	return NDC_to_shadowmap * ortho_scale * ortho_translate * light_view;

}

std::ostream& operator<<(std::ostream& os, const matrix4x4& m)
{
	os << m[0][0] << " " << m[0][1] << " " << m[0][2] << " " << m[0][3] << std::endl;
	os << m[1][0] << " " << m[1][1] << " " << m[1][2] << " " << m[1][3] << std::endl;
	os << m[2][0] << " " << m[2][1] << " " << m[2][2] << " " << m[2][3] << std::endl;
	os << m[3][0] << " " << m[3][1] << " " << m[3][2] << " " << m[3][3] << std::endl;
	return os;
}

matrix4x4 matrix4x4::inverse() const
{
	matrix4x4 result; // 初始化为单位矩阵，作为增广矩阵的右半部分
	float temp[4][8]; // 临时二维数组 (4行8列)

	// 1. 初始化增广矩阵 [A|I]
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			temp[i][j] = m[i][j];         // 原矩阵 (左半边)
			temp[i][j + 4] = (i == j) ? 1.0f : 0.0f; // 单位矩阵 (右半边)
		}
	}

	// 2. 高斯消元 (变成上三角矩阵)
	for (int i = 0; i < 4; ++i) {
		// 查找主元 (选当前列绝对值最大的行，防止除以0)
		int maxRow = i;
		for (int k = i + 1; k < 4; ++k) {
			if (std::abs(temp[k][i]) > std::abs(temp[maxRow][i])) {
				maxRow = k;
			}
		}

		// 交换当前行和主元行
		if (maxRow != i) {
			for (int j = 0; j < 8; ++j) {
				std::swap(temp[i][j], temp[maxRow][j]);
			}
		}

		// 如果主元接近 0，说明矩阵不可逆
		if (std::abs(temp[i][i]) < 1e-9) {
			std::cerr << "Error: Matrix is singular and cannot be inverted!" << std::endl;
			return matrix4x4(); // 返回单位矩阵或空矩阵，防止崩溃
		}

		// 将当前主元行归一化 (使主元变为 1)
		float pivot = temp[i][i];
		for (int j = 0; j < 8; ++j) {
			temp[i][j] /= pivot;
		}

		// 将其他行的当前列元素消为 0
		for (int k = 0; k < 4; ++k) {
			if (k != i) {
				float factor = temp[k][i];
				for (int j = 0; j < 8; ++j) {
					temp[k][j] -= factor * temp[i][j];
				}
			}
		}
	}

	// 3. 把右侧的逆矩阵提取到 result 中
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			result.m[i][j] = temp[i][j + 4];
		}
	}

	return result;
}

matrix4x4 matrix4x4::transpose() const
{
	matrix4x4 result;
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			result[i][j] = m[j][i];
		}
	}

	return result;
}
