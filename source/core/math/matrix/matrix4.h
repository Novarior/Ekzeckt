#ifndef CPP_MATH_MATRIX4_HPP
#define CPP_MATH_MATRIX4_HPP

#include "../mathUtils.hpp"
#include "../vectors/vector4.h"

struct matrix4x4 {
private:
	float minor(unsigned row, unsigned col) const;
public:
	//matrix4x4(float _m11 = 0.0f, float _m12 = 0.0f, float _m13 = 0.0f, float _m14 = 0.0f,
	//		  float _m21 = 0.0f, float _m22 = 0.0f, float _m23 = 0.0f, float _m24 = 0.0f,
	//		  float _m31 = 0.0f, float _m32 = 0.0f, float _m33 = 0.0f, float _m34 = 0.0f,
	//		  float _m41 = 0.0f, float _m42 = 0.0f, float _m43 = 0.0f, float _m44 = 0.0f);

	float m[4][4]{};
public:
	// return matrix with 0 everyhere
	static matrix4x4 zero();
	// return unit matrix
	static matrix4x4 identity();
	// Trranspose matrix, flip row on col
	matrix4x4 transpose() const;
	// return sum of diagonal entries
	float trace() const;
	// der(m) return number that cchaaracterise matrix
	float determinant() const;
	// Inverse matrix
	matrix4x4 inverse() const;
	// check matrix for precision on 1e-5f range
	bool nearlyEquals(const matrix4x4& other, float epsilon = mmath::EPSILON) const;

	// rotation
	static matrix4x4 rotationX(float angle);
	static matrix4x4 rotationY(float angle);
	static matrix4x4 rotationZ(float angle);
	static matrix4x4 rotationXYZ(float _Xa, float _Ya, float _Za);

	void set(unsigned row, unsigned col, float value);

	// matrix operations
	friend inline matrix4x4 operator+(const matrix4x4& left, const matrix4x4& right);
	friend inline matrix4x4 operator-(const matrix4x4& left, const matrix4x4& right);
	friend inline matrix4x4 operator*(const matrix4x4& left, const matrix4x4& right);
	friend inline matrix4x4 operator*(const matrix4x4& left, const float scale);
	friend inline matrix4x4 operator+=(matrix4x4& left, const matrix4x4& right);
	friend inline matrix4x4 operator-=(matrix4x4& left, const matrix4x4& right);
	friend inline matrix4x4 operator*=(matrix4x4& left, const matrix4x4& right);
	friend inline matrix4x4 operator*=(matrix4x4& left, const float scale);
	friend inline matrix4x4 operator/(const matrix4x4& left, const float scale);
	friend inline bool operator==(const matrix4x4& left, const matrix4x4& right);
	friend inline bool operator!=(const matrix4x4& left, const matrix4x4& right);

	// operators withj other structures
	inline vector4 operator*( const vector4& right)const ;

	// accesss opperators
	inline float& operator()(unsigned row, unsigned col);
	inline const float& operator()(unsigned row, unsigned col) const;
};
#include "matrix4.inl"

#endif