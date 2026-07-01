#include "camera.h"

matrix4x4 Camera::lookatmatrix() const {
	matrix4x4 T_view;
	T_view[0][3] = -position.x;
	T_view[1][3] = -position.y;
	T_view[2][3] = -position.z;


	matrix4x4 R_view;

	vector3 forward = normalize(lookat - position).toVector3();
	vector3 temp_updirection = normalize(updirection).toVector3();

	vector3 right = cross(forward, temp_updirection).normalize();
	vector3 up = cross(forward, right).normalize();


	R_view[0] = right.toVector4Vector();
	R_view[1] = up.toVector4Vector();
	R_view[2] = (-forward).toVector4Vector();


	return R_view * T_view;
}
