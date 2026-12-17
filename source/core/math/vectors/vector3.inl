/// some code
#include "vector3.h"

inline vector3 vector3::operator+(const vector3& _vec) const {
	return {
		x + _vec.x,
		y + _vec.y,
		z + _vec.z};
}

inline vector3& vector3::operator+=(const vector3& _vec3) {
	x += _vec3.x;
	y += _vec3.y;
	z += _vec3.z;
	return *this;
}

inline vector3 vector3::operator-(const vector3& _vec) const {
	return {
		x - _vec.x,
		y - _vec.y,
		z - _vec.z};
}

inline vector3& vector3::operator-=(const vector3& _vec3) {
	x -= _vec3.x;
	y -= _vec3.y;
	z -= _vec3.z;
	return *this;
}

inline vector3 operator*(float scalar, const vector3& vector) {
	return vector * scalar;
}

inline vector3 vector3::operator*(float scalar) const {
	return {
		x * scalar,
		y * scalar,
		z * scalar};
}

// Dot connection test

inline vector3& vector3::operator*=(float scalar) {
	x *= scalar;
	y *= scalar;
	z *= scalar;
	return *this;
}

inline vector3& vector3::operator*=(const vector3& _vec3) {
	x *= _vec3.x;
	y *= _vec3.y;
	z *= _vec3.z;
	return *this;
}

inline vector3 vector3::operator/(float scalar) const {
	return {
		x / scalar,
		y / scalar,
		z / scalar};
}

inline vector3& vector3::operator/=(float scalar) {
	x /= scalar;
	y /= scalar;
	z /= scalar;
	return *this;
}
