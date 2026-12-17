#ifndef CPP_MATH_VECTOR3_HPP
#define CPP_MATH_VECTOR3_HPP
#include "../mathDefines.h"


struct vector3 {
	vector3(float _x = 0.f, float _y = 0.f, float _z = 0.f);

	float x, y, z;

	inline vector3 operator+(const vector3& _vec) const;
	inline vector3& operator+=(const vector3& _vec3);
	inline vector3 operator-(const vector3& _vec) const;
	inline vector3& operator-=(const vector3& _vec3);
	inline vector3 operator*(float scalar) const;
	inline vector3& operator*=(float scalar);
	inline vector3& operator*=(const vector3& _vec3);

	inline vector3 operator/(float scalar) const;
	inline vector3& operator/=(float scalar);

	float length() const;
	float lengthSquared() const;

	void normalaise();
	vector3 normalaised() const;

	float dot(const vector3& _vel) const;
	vector3 cross(const vector3& _vel) const;

	float distanceTo(const vector3& other) const;
	float distanceSquaredTo(const vector3& other) const;
	bool nearlyEquals(const vector3& other, float epsilon = mmath::EPSILON) const;

};

#include "vector3.inl"

#endif // CPP_MATH_VECTOR3_HPP