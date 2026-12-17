#include "vector2.h"

inline vector2 vector2::operator+(const vector2& _vec) const {
	return {
		x + _vec.x,
		y + _vec.y};
}

inline vector2 vector2::operator-(const vector2& _vec) const {
	return {
		x - _vec.x,
		y - _vec.y,};
}
inline vector2 vector2::operator*(float scalar) const {
	return {
		x * scalar,
		y * scalar};
}
inline vector2 vector2::operator/(float scalar) const {
	return {
		x / scalar,
		y / scalar};
}