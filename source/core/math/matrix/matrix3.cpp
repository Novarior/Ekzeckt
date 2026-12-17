#include <cmath>

#include "matrix3.h"
//matrix3x3::matrix3x3(float _m11, float _m12, float _m13,
//					 float _m21, float _m22, float _m23,
//					 float _m31, float _m32, float _m33) {
//	m[0][0] = _m11; m[0][1] = _m12; m[0][2] = _m13;
//	m[1][0] = _m21; m[1][1] = _m22; m[1][2] = _m23;
//	m[2][0] = _m31; m[2][1] = _m32; m[2][2] = _m33;
//};

matrix3x3 matrix3x3::zero() {
	return matrix3x3();
}

matrix3x3 matrix3x3::transpose() const {
	matrix3x3 res;
	for (int r = 0; r < 3; r++)
		for (int c = 0; c < 3; c++)
			res.m[c][r] = m[r][c];
	return res;
}

float matrix3x3::trace() const {
	float res = 0;
	for (int x = 0; x < 3; x++)
		res += m[x][x];
	return res;
}

float matrix3x3::determinant() const {
	// a b c
	// d e f
	// g h i
	// det(m) = a - b + c;
	return
		m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) -
		m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
		m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
}

matrix3x3 matrix3x3::inverse() const {
	float det = this->determinant();
	if (std::abs(det) < mmath::EPSILON)
		return matrix3x3::zero();

	matrix3x3 confactors;
	matrix3x3 res;

	for (int r = 0; r < 3; r++)
		for (int c = 0; c < 3; c++) {
			float sing = ((r + c) % 2 == 0) ? 1.0f : -1.0f;
			confactors(r, c) = sing * minor(r, c);
		}

	res = confactors.transpose();

	for (int r = 0; r < 3; r++)
		for (int c = 0; c < 3; c++)
			res(r, c) /= det;

	return res;
}

matrix3x3 matrix3x3::identity() {
	matrix3x3 res;
	res.m[0][0] = 1.0f;
	res.m[1][1] = 1.0f;
	res.m[2][2] = 1.0f;

	return res;
}

void matrix3x3::set(unsigned row, unsigned col, float value) {
	m[row][col] = value;
}

float matrix3x3::minor(unsigned row, unsigned col) const {
	float value[4]{};
	int index = 0;

	for (int r = 0; r < 3; r++)
		for (int c = 0; c < 3; c++) {
			if (r == row || c == col) continue;

			value[index++] = m[r][c];
		}
	return value[0] * value[3] - value[1] * value[2];
}

bool matrix3x3::nearlyEquals(const matrix3x3& other, float epsilon) const {
	for (int r = 0; r < 3; r++)
		for (int c = 0; c < 3; c++)
			if (std::abs(m[r][c] - other(r, c)) >= epsilon)
				return false;
	return true;
}

matrix3x3 matrix3x3::rotationX(float angle) {
	float c = std::cos(angle);
	float s = std::sin(angle);

	return matrix3x3{{
		{ 1.f, 0.f, 0.f },
		{ 0.f,	 c,  -s },
		{ 0.f,   s,   c }
	}};
}

matrix3x3 matrix3x3::rotationY(float angle) {
	float c = std::cos(angle);
	float s = std::sin(angle);

	return matrix3x3{{
		{	c, 0.f,	  s },
		{ 0.f, 1.f, 0.f },
		{  -s, 0.f,	  c }
	}};
}
matrix3x3 matrix3x3::rotationZ(float angle) {
	float c = std::cos(angle);
	float s = std::sin(angle);

	return matrix3x3{{
		{   c,	-s, 0.f },
		{   s,	 c, 0.f },
		{ 0.f, 0.f, 1.f }
	}};
}
