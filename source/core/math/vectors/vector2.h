#ifndef CPP_MATH_VECTOR2_HPP
#define CPP_MATH_VECTOR2_HPP

struct vector2 {
	vector2(float _x = 0.f, float _y = 0.f);

	float x, y;

	inline vector2 operator+(const vector2& _vec) const;
	inline vector2 operator-(const vector2& _vec) const;
	inline vector2 operator*(float scalar) const;
	inline vector2 operator/(float scalar) const;

	float length() const;
	float lengthSquared() const;

	void normalaise();
	vector2 normalaised() const;

	float dot(const vector2& _vel) const;
	float cross(const vector2& _vel) const;

};

#include "vector2.inl"

#endif CPP_MATH_vector2_HPP