#include <cmath>

#include "matrix4.h"
#include "matrix3.h"

//matrix4x4::matrix4x4(float _m11, float _m12, float _m13, float _m14,
//					 float _m21, float _m22, float _m23, float _m24,
//					 float _m31, float _m32, float _m33, float _m34,
//					 float _m41, float _m42, float _m43, float _m44) {
//	m[0][0] = _m11; m[0][1] = _m12; m[0][2] = _m13; m[0][3] = _m14;
//	m[1][0] = _m21; m[1][1] = _m22; m[1][2] = _m23; m[1][3] = _m24;
//	m[2][0] = _m31; m[2][1] = _m32; m[2][2] = _m33; m[2][3] = _m34;
//	m[3][0] = _m41; m[3][1] = _m42; m[3][2] = _m43; m[3][3] = _m44;
//};

float matrix4x4::minor(unsigned row, unsigned col) const {
	matrix3x3 sub;
	// a  b  c  d
	// e  f  g  h 
	// i  j  k  l
	// m  n  o  p
	for (unsigned r = 0; r < 3; ++r)
		for (unsigned c = 0; c < 3; ++c) {
			unsigned srcRow = r + (r >= row ? 1 : 0);
			unsigned srcCol = c + (c >= col ? 1 : 0);
			sub(r, c) = m[srcRow][srcCol];
		}

	return sub.determinant();
}

matrix4x4 matrix4x4::zero() {
	return matrix4x4();
}

matrix4x4 matrix4x4::transpose() const {
	matrix4x4 res;
	for (int x = 0; x < 4; x++)
		for (int y = 0; y < 4; y++)
			res.m[x][y] = m[y][x];
	return res;
}

float matrix4x4::trace() const {
	float res = 0;
	for (int x = 0; x < 4; x++)
		res += m[x][x];
	return res;
}

float matrix4x4::determinant() const {
	// a  b  c  d
	// e  f  g  h 
	// i  j  k  l
	// m  n  o  p
	// det(m) = a - b + c - d;
	return
		m[0][0] * (// A	
				   m[1][1] * (m[2][2] * m[3][3] - m[3][2] * m[2][3]) -  // f * (kp - lo) -
				   m[1][2] * (m[2][1] * m[3][3] - m[2][3] * m[3][1]) +  // g * (jp - ln) +
				   m[1][3] * (m[2][1] * m[3][2] - m[2][2] * m[3][1])    // h * (jo - kn)
				   ) -
		m[0][1] * (// B 			 
				   m[1][0] * (m[2][2] * m[3][3] - m[3][2] * m[2][3]) -  // e * (kp - ol) -
				   m[1][2] * (m[2][0] * m[3][3] - m[2][3] * m[3][0]) +  // g * (ip - lm) +
				   m[1][3] * (m[2][0] * m[3][2] - m[2][2] * m[3][0])    // h * (io - km)
				   ) +
		m[0][2] * (// C
				   m[1][0] * (m[2][1] * m[3][3] - m[2][3] * m[3][1]) -  // e * (jp - ln) -
				   m[1][1] * (m[2][0] * m[3][3] - m[2][3] * m[3][0]) +  // f * (ip - lm) +
				   m[1][3] * (m[2][0] * m[3][1] - m[2][1] * m[3][0])    // h * (in - jm)
				   ) -
		m[0][3] * (// D
				   m[1][0] * (m[2][1] * m[3][2] - m[2][2] * m[3][1]) -  // e * (jo - kn) -
				   m[1][1] * (m[2][0] * m[3][2] - m[2][2] * m[3][0]) +  // f * (io - km) +
				   m[1][2] * (m[2][0] * m[3][1] - m[2][1] * m[3][0])    // g * (in - jm)
				   );
}

matrix4x4 matrix4x4::identity() {
	matrix4x4 res;
	res.m[0][0] = 1.0f;
	res.m[1][1] = 1.0f;
	res.m[2][2] = 1.0f;
	res.m[3][3] = 1.0f;

	return res;
}

matrix4x4 matrix4x4::inverse() const {
	float det = this->determinant();
	if (std::abs(det) < mmath::EPSILON)
		return matrix4x4::zero();

	matrix4x4 confactors;
	matrix4x4 res;

	for (int r = 0; r < 4; r++)
		for (int c = 0; c < 4; c++) {
			float sing = ((r + c) % 2 == 0) ? 1.0f : -1.0f;
			confactors(r, c) = sing * minor(r, c);
		}

	res = confactors.transpose();

	for (int r = 0; r < 4; r++)
		for (int c = 0; c < 4; c++)
			res(r, c) /= det;

	return res;
}
bool matrix4x4::nearlyEquals(const matrix4x4& other, float epsilon) const {
	for (int r = 0; r < 4; r++)
		for (int c = 0; c < 4; c++)
			if (std::abs(m[r][c] - other(r, c)) >= epsilon)
				return false;
	return true;
}
matrix4x4 matrix4x4::rotationX(float angle) {
	float c = std::cos(angle);
	float s = std::sin(angle);

	return matrix4x4{{
		{1.f, 0.f, 0.f, 0.f},
		{0.f,	 c,  -s, 0.f},
		{0.f,   s,   c, 0.f},
		{0.f, 0.f, 0.f, 1.f}
	}};
}

matrix4x4 matrix4x4::rotationY(float angle) {
	float c = std::cos(angle);
	float s = std::sin(angle);

	return matrix4x4{{
		{c, 0.f,	  s, 0.f},
		{0.f, 1.f, 0.f, 0.f},
		{-s, 0.f,	  c, 0.f},
		{0.f, 0.f, 0.f, 1.f}
	}};
}
matrix4x4 matrix4x4::rotationZ(float angle) {
	float c = std::cos(angle);
	float s = std::sin(angle);

	return matrix4x4{{
		{c,	-s, 0.f, 0.f},
		{s,	 c, 0.f, 0.f},
		{0.f, 0.f, 1.f, 0.f},
		{0.f, 0.f, 0.f, 1.f}
	}};
}

matrix4x4 matrix4x4::rotationXYZ(float _Xa, float _Ya, float _Za) {
	float cx = std::cos(_Xa);
	float sx = std::sin(_Xa);
	float cy = std::cos(_Ya);
	float sy = std::sin(_Ya);
	float cz = std::cos(_Za);
	float sz = std::sin(_Za);

	return matrix4x4{{
		{cz * cy, cz * sy * sx - sz * cx, cz * sy * cx + sz * sx, 0.f},
		{sz * cy, sz * sy * sx + cz * cx, sz * sy * cx - cz * sx, 0.f},
		{-sy,          cy * sx,        cy * cx, 0.f},
		{0.f,            0.f,			  0.f, 1.f}
	}};
}

void matrix4x4::set(unsigned row, unsigned col, float value) {
	m[row][col] = value;
}