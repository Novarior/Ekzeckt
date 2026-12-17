#include "vector4.h"

inline vector4 vector4::operator+(const vector4& other) const {
	return {
		x + other.x,
		y + other.y,
		z + other.z,
		w + other.w
	};
}

inline vector4& vector4::operator+=(const vector4& other) {
	x += other.x;
	y += other.y;
	z += other.z;
	w += other.w;
	return *this;
}

inline vector4 vector4::operator-(const vector4& other) const {
	return {
		x - other.x,
		y - other.y,
		z - other.z,
		w - other.w
	};
}


inline vector4& vector4::operator-=(const vector4& other) {
	x -= other.x;
	y -= other.y;
	z -= other.z;
	w -= other.w;
	return *this;
}

inline vector4 vector4::operator*(float scalar) const {
	return {
		x * scalar,
		y * scalar,
		z * scalar,
		w * scalar
	};
}

inline vector4& vector4::operator*=(float scalar) {
	x *= scalar;
	y *= scalar;
	z *= scalar;
	w *= scalar;

	return *this;
}

inline vector4 vector4::operator/(float scalar) const {
	return {
		x / scalar,
		y / scalar,
		z / scalar,
		w / scalar
	};
}

inline vector4& vector4::operator/=(float scalar) {
	x /= scalar;
	y /= scalar;
	z /= scalar;
	w /= scalar;

	return *this;
}
