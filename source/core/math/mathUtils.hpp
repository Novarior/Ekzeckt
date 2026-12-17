#ifndef CPP_MATH_CORE_HPP
#define CPP_MATH_CORE_HPP
#define _USE_MATH_DEFINES

#include <random>
#include <math.h>

#include "mathDefines.h"
namespace mmath {

// interpolations
namespace interpolation {
  //////////////////////                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         //
 /// INTERPOLATIONS ///
//////////////////////

double LinInter(double t, double a, double b);
double CosInter(double t, double a, double b);
double CubicInter(double t, double a, double b);
double QuinticInter(double t, double a, double b);
double QuarticInter(double t, double a, double b);
double QuadraticInter(double t, double a, double b);
double HermiteInter(double t, double a, double b);
}; // namespace interpolation

const double randZeroToOne();

// SplitMix64 — small, fast hash
static inline uint64_t splitmix64(uint64_t x) {
	x += 0x9e3779b97f4a7c15ULL;
	x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
	x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
	return x ^ (x >> 31);
}

const float normalize(float value);
const double normalize(double value);

// fade function
static const double Fade(double t) {
	return t * t * t * (t * (t * 6 - 15) + 10);
}

// gradient
double Gradient_v4(int hash, double x, double y);
double Gradient_v16(int hash, double x, double y);

const double Rescale(double r_value, double minInput, double maxInput, double minOutput, double maxOutput);

template <typename _val>
inline _val calcCharSize(_val _rx, _val _ry, _val _m = 60) {
	return static_cast<_val>((_rx + _ry) / _m);
}

template<typename _val>
inline _val clamp(const _val& value, const _val& lo, const _val& hi) {
	return (value < lo) ? lo : (value > hi ? hi : value);
}

template <typename _val>
_val randIntFromToNum(_val _min, _val _max) {
	return _min + (rand() / (RAND_MAX / (_max - _min)));
}

template <typename _val>
inline _val p2pX(_val _percent, _val _size) {
	return (_val)(floor(((_size) * (_percent / 100.f))));
}
}; // namespace mmath

#endif // CPP_MATH_CORE_HPP