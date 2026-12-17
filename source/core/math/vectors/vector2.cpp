#include "vector2.h"
#include <cmath>


vector2::vector2(float _x, float _y):
	x(_x), y(_y) {}

inline float vector2::length() const {
	return std::sqrt(lengthSquared());
}

float vector2::lengthSquared() const {
	return x * x + y * y;
}

void vector2::normalaise() {
	*this = normalaised();
}

vector2 vector2::normalaised() const {
	float len = length();
	if (len == 0.f)
		return {};
	return *this / len;
}

float vector2::dot(const vector2& _vec) const {
	return	x * _vec.x + y * _vec.y;
}

float vector2::cross(const vector2& _vec) const {
	return x * _vec.y - y * _vec.x;
}

