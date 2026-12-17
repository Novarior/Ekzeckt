/// some code
#include "matrix3.h"

inline matrix3x3 operator+(const matrix3x3& left, const matrix3x3& right) {
	matrix3x3 res;
	for (int x = 0; x < 3; x++)
		for (int y = 0; y < 3; y++)
			res.m[x][y] = left.m[x][y] + right.m[x][y];
	return res;
}


inline matrix3x3 operator+=(matrix3x3& left, const matrix3x3& right) {
	left = left + right;
	return left;
}

inline matrix3x3 operator-(const matrix3x3& left, const matrix3x3& right) {
	matrix3x3 res;
	for (int x = 0; x < 3; x++)
		for (int y = 0; y < 3; y++)
			res.m[x][y] = left.m[x][y] - right.m[x][y];
	return res;
}

inline matrix3x3 operator-=(matrix3x3& left, const matrix3x3& right) {
	left = left - right;
	return left;
}

inline matrix3x3 operator*(const matrix3x3& left, const float scale) {
	matrix3x3 res;
	for (int x = 0; x < 3; x++)
		for (int y = 0; y < 3; y++)
			res.m[x][y] = left.m[x][y] * scale;
	return res;
}

inline matrix3x3 operator*=(matrix3x3& left, const float scale) {
	left = left * scale;
	return left;
}

inline matrix3x3 operator*(const matrix3x3& left, const matrix3x3& right) {
	matrix3x3 res;
	for (int x = 0; x < 3; x++)
		for (int y = 0; y < 3; y++)
			for (int z = 0; z < 3; z++)
				res.m[x][y] += left.m[x][z] * right.m[z][y];
	return res;
}

inline matrix3x3 operator*=(matrix3x3& left, const matrix3x3& right) {
	matrix3x3 res = left * right;
	left = res;
	return left;
}

inline matrix3x3 operator/(const matrix3x3& left, const float scale) {
	matrix3x3 res;
	for (int x = 0; x < 3; x++)
		for (int y = 0; y < 3; y++)
			res.m[x][y] = left.m[x][y] / scale;
	return res;
}

inline bool operator==(const matrix3x3& left, const matrix3x3& right) {
	return
		left.m[0][0] == right.m[0][0] && left.m[0][1] == right.m[0][1] && left.m[0][2] == right.m[0][2] &&
		left.m[1][0] == right.m[1][0] && left.m[1][1] == right.m[1][1] && left.m[1][2] == right.m[1][2] &&
		left.m[2][0] == right.m[2][0] && left.m[2][1] == right.m[2][1] && left.m[2][2] == right.m[2][2];
}

inline bool operator!=(const matrix3x3& left, const matrix3x3& right) {
	return !(left == right);
}

inline vector3 matrix3x3::operator*(const vector3& right) const {
	return	{
		m[0][0] * right.x + m[0][1] * right.y + m[0][2] * right.z,
		m[1][0] * right.x + m[1][1] * right.y + m[1][2] * right.z,
		m[2][0] * right.x + m[2][1] * right.y + m[2][2] * right.z};

}

inline float& matrix3x3::operator()(unsigned row, unsigned col) {
	return m[row][col];
}

inline const float& matrix3x3::operator()(unsigned row, unsigned col) const {
	return m[row][col];
}