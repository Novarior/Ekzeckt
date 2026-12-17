/// some code
#include "matrix4.h"

inline matrix4x4 operator+(const matrix4x4& left, const matrix4x4& right) {
	matrix4x4 res;
	for (int x = 0; x < 4; x++)
		for (int y = 0; y < 4; y++)
			res.m[x][y] = left.m[x][y] + right.m[x][y];
	return res;
}

inline matrix4x4 operator+=(matrix4x4& left, const matrix4x4& right) {
	left = left + right;
	return left;
}

inline matrix4x4 operator-(const matrix4x4& left, const matrix4x4& right) {
	matrix4x4 res;
	for (int x = 0; x < 4; x++)
		for (int y = 0; y < 4; y++)
			res.m[x][y] = left.m[x][y] - right.m[x][y];
	return res;
}

inline matrix4x4 operator-=(matrix4x4& left, const matrix4x4& right) {
	left = left - right;
	return left;
}

inline matrix4x4 operator*(const matrix4x4& left, const float scale) {
	matrix4x4 res;
	for (int x = 0; x < 4; x++)
		for (int y = 0; y < 4; y++)
			res.m[x][y] = left.m[x][y] * scale;
	return res;
}

inline matrix4x4 operator*=(matrix4x4& left, const float scale) {
	left = left * scale;
	return left;
}

inline matrix4x4 operator*(const matrix4x4& left, const matrix4x4& right) {
	matrix4x4 res;
	for (int x = 0; x < 4; x++)
		for (int y = 0; y < 4; y++)
			for (int z = 0; z < 4; z++)
				res.m[x][y] += left.m[x][z] * right.m[z][y];
	return res;
}

inline matrix4x4 operator*=(matrix4x4& left, const matrix4x4& right) {
	left = left * right;
	return left;
}

inline matrix4x4 operator/(const matrix4x4& left, const float scale) {
	matrix4x4 res;
	for (int x = 0; x < 4; x++)
		for (int y = 0; y < 4; y++)
			res.m[x][y] = left.m[x][y] / scale;
	return res;
}

inline bool operator==(const matrix4x4& left, const matrix4x4& right) {
	bool flag =
		left.m[0][0] == right.m[0][0] && left.m[0][1] == right.m[0][1] && left.m[0][2] == right.m[0][2] && left.m[0][3] == right.m[0][3] &&
		left.m[1][0] == right.m[1][0] && left.m[1][1] == right.m[1][1] && left.m[1][2] == right.m[1][2] && left.m[1][3] == right.m[1][3] &&
		left.m[2][0] == right.m[2][0] && left.m[2][1] == right.m[2][1] && left.m[2][2] == right.m[2][2] && left.m[2][3] == right.m[2][3] &&
		left.m[3][0] == right.m[3][0] && left.m[3][1] == right.m[3][1] && left.m[3][2] == right.m[3][2] && left.m[3][3] == right.m[3][3];
	return flag;
}

inline bool operator!=(const matrix4x4& left, const matrix4x4& right) {
	return !(left == right);
}

inline float& matrix4x4::operator()(unsigned row, unsigned col) {
	return m[row][col];
}

inline const float& matrix4x4::operator()(unsigned row, unsigned col) const {
	return m[row][col];
}

inline vector4 matrix4x4::operator*(const vector4& right) const {
	return {
		m[0][0] * right.x + m[0][1] * right.y + m[0][2] * right.z + m[0][3] * right.w,
		m[1][0] * right.x + m[1][1] * right.y + m[1][2] * right.z + m[1][3] * right.w,
		m[2][0] * right.x + m[2][1] * right.y + m[2][2] * right.z + m[2][3] * right.w,
		m[3][0] * right.x + m[3][1] * right.y + m[3][2] * right.z + m[3][3] * right.w
	};
}
