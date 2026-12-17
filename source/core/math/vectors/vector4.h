#ifndef CPP_MATH_VECTOR4_HPP
#define CPP_MATH_VECTOR4_HPP

#include "../mathDefines.h"
struct vector4 {
	vector4(float _x = 0.f, float _y = 0.f, float _z = 0.f, float _w = 0.f);

	float x, y, z, w;

	inline vector4 operator+(const vector4& other) const;
	inline vector4& operator+=(const vector4& other);
	inline vector4 operator-(const vector4& other) const;
	inline vector4& operator-=(const vector4& other);
	inline vector4 operator*(float scalar) const;
	inline vector4& operator*=(float scalar);
	inline vector4 operator/(float scalar) const;
	inline vector4& operator/=(float scalar);

	// Euclidean 4D operations include w; normalization is not perspective division.
	float length() const;
	float lengthSquared() const;
	void normalaise();
	vector4 normalaised() const;
	float dot(const vector4& other) const;
	bool nearlyEquals(const vector4& other, float epsilon = mmath::EPSILON) const;
};

#include "vector4.inl"

#endif //  