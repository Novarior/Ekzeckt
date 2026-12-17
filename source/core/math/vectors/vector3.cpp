#include "vector3.h"
#include <cmath>

vector3::vector3(float _x, float _y, float _z):
	x(_x), y(_y), z(_z) {}

float vector3::length() const {
	return std::sqrt(lengthSquared());
}

float vector3::lengthSquared() const {
	return x * x + y * y + z * z;
}

void vector3::normalaise() {
	*this = normalaised();
}

vector3 vector3::normalaised() const {
	float len = length();
	if (len == 0.f)
		return {};
	return *this / len;
}

float vector3::dot(const vector3& _vec) const {
	return
		x * _vec.x +
		y * _vec.y +
		z * _vec.z;
}

vector3 vector3::cross(const vector3& _vec) const {
	return {
		y * _vec.z - z * _vec.y,
		z * _vec.x - x * _vec.z,
		x * _vec.y - y * _vec.x};
}

float vector3::distanceTo(const vector3& other) const {
	return std::sqrt(distanceSquaredTo(other));
}
float vector3::distanceSquaredTo(const vector3& other) const {
	return (*this - other).lengthSquared();
}

bool vector3::nearlyEquals(const vector3& other, float epsilon) const {
	return
		std::abs(x - other.x) <= epsilon &&
		std::abs(y - other.y) <= epsilon &&
		std::abs(z - other.z) <= epsilon;
}

