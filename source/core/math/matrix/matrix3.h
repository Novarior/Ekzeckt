#ifndef CPP_MATH_MATRIX3_HPP
#define CPP_MATH_MATRIX3_HPP

#include "../vectors/vector3.h"
#include "../mathUtils.hpp"

struct matrix3x3 {
private:
	float minor(unsigned row, unsigned col) const;
public:
	//matrix3x3( float _m11 = 0.0f, float _m12 = 0.0f, float _m13 = 0.0f,
	//		     float _m21 = 0.0f, float _m22 = 0.0f, float _m23 = 0.0f,
	//			 float _m31 = 0.0f, float _m32 = 0.0f, float _m33 = 0.0f);


	float m[3][3]{};

	// return matrix with 0 everyhere
	static matrix3x3 zero();
	// return unit matrix
	static matrix3x3 identity();
	// Trranspose matrix, flip row on col
	matrix3x3 transpose() const;
	// return sum of diagonal entries
	float trace() const;
	// der(m) return number that cchaaracterise matrix
	float determinant() const;
	// Inverse matrix
	matrix3x3 inverse() const;
	// check matrix for precision on 1e-5f range
	bool nearlyEquals(const matrix3x3& other, float epsilon = mmath::EPSILON) const;
	// rotation
	static matrix3x3 rotationX(float angle);
	static matrix3x3 rotationY(float angle);
	static matrix3x3 rotationZ(float angle);

	void set(unsigned row, unsigned col, float value);

	// matrix operations
	friend inline matrix3x3 operator+(const matrix3x3& left, const matrix3x3& right);
	friend inline matrix3x3 operator-(const matrix3x3& left, const matrix3x3& right);
	friend inline matrix3x3 operator*(const matrix3x3& left, const matrix3x3& right);
	friend inline matrix3x3 operator*(const matrix3x3& left, const float scale);
	friend inline matrix3x3 operator+=(matrix3x3& left, const matrix3x3& right);
	friend inline matrix3x3 operator-=(matrix3x3& left, const matrix3x3& right);
	friend inline matrix3x3 operator*=(matrix3x3& left, const matrix3x3& right);
	friend inline matrix3x3 operator*=(matrix3x3& left, const float scale);
	friend inline matrix3x3 operator/(const matrix3x3& left, const float scale);
	friend inline bool operator==(const matrix3x3& left, const matrix3x3& right);
	friend inline bool operator!=(const matrix3x3& left, const matrix3x3& right);

	// operators withj other structures
	inline vector3 operator*(const vector3& right)const;

	//accesss overload
	inline const float& operator()(unsigned row, unsigned col) const;
	inline float& operator()(unsigned row, unsigned col);
};
#include "matrix3.inl"

#endif