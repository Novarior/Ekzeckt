#include "vector4.h"
#include <cmath>

vector4::vector4(float _x, float _y, float _z, float _w)
	:x(_x), y(_y), z(_z), w(_w) {}

float vector4::length() const {
	return std::sqrt(lengthSquared());
}

float vector4::lengthSquared() const {
	return x * x + y * y + z * z + w * w;
}

void vector4::normalaise() {
	*this = normalaised();
}

vector4 vector4::normalaised() const {
	float len = length();
	if (len == 0.0f)
		return {};
	return *this / len;
}

float vector4::dot(const vector4& other) const {
	return
		x * other.x + y * other.y + z * other.z + w * other.w;
}

bool vector4::nearlyEquals(const vector4& other, float epsilon) const {
	return
		std::abs(x - other.x) <= epsilon &&
		std::abs(y - other.y) <= epsilon &&
		std::abs(z - other.z) <= epsilon &&
		std::abs(w - other.w) <= epsilon;
}
