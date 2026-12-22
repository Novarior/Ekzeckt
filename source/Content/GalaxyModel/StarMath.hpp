#pragma once
#define _USE_MATH_DEFINES

#include <math.h>
#include <SFML/Graphics.hpp>

namespace stm {
enum StarSprectralClass {
	CLASS_O, CLASS_B, CLASS_A, CLASS_F, CLASS_G, CLASS_K, CLASS_M
};
enum StarTypeClasification {
	TYPE_MAIN, TYPE_GIANT, TYPE_DWARF, TYPE_SUPERGIGANT
};

inline unsigned getStarTemperatureByMass(float mass) {
	return unsigned(5800 * std::pow(mass, 0.55f));
}

inline float getRadiusFromMass(float mass) {
	return std::pow(mass, 0.8f);
}


inline uint8_t getStarLuminosity(float radius, unsigned temperature) {
	// Calculate raw luminosity using Stefan-Boltzmann law
	double sigma = 5.670374419e-8;
	float lum = 4 * M_PI * std::pow(radius, 2) * sigma * std::pow(temperature, 4);
	// Apply logarithmic scaling to compress huge range into manageable values
	// log10 helps because luminosity spans many orders of magnitude
	float logLum = std::log(std::max(lum, 1e-10f)); // Avoid log(0)

	// Map to 0-255 range
	// Sun's luminosity ≈ 3.828e26 W, so log10(Sun_lum) ≈ 26.58
	// Typical star range: 10^23 to 10^31 W (log: 23-31)
	// Normalize to 0.0-1.0 range
	float normalized = (logLum - 10.f) / 15.f; // Adjust based on expected range
	normalized = std::clamp(normalized, 0.3f, 1.f);

	return static_cast<uint8_t>(normalized * 255.f);
}

inline const StarSprectralClass getSpectralClass(float mass) {
	if (mass < 0.5f) return StarSprectralClass::CLASS_M;
	else if (mass < 0.8f) return StarSprectralClass::CLASS_K;
	else if (mass < 1.05f) return StarSprectralClass::CLASS_G;
	else if (mass < 1.4f) return StarSprectralClass::CLASS_F;
	else if (mass < 2.1f) return StarSprectralClass::CLASS_A;
	else if (mass < 16.f) return StarSprectralClass::CLASS_B;
	else return StarSprectralClass::CLASS_O;
}

inline const sf::Color getStarColorByMass(float mass) {
	if (mass < 0.5f) return sf::Color(255, 185, 113);
	else if (mass < 0.8f) return sf::Color(255, 221, 186);
	else if (mass < 1.05f) return sf::Color(255, 239, 228);
	else if (mass < 1.4f) return sf::Color(250, 246, 255);
	else if (mass < 2.1f) return sf::Color(217, 225, 255);
	else if (mass < 16.f) return sf::Color(171, 193, 255);
	else return sf::Color(156, 182, 255);
}

inline const sf::Color getStarColor(float randomValue) {
	randomValue = randomValue * 6.0f; // Перетворюємо в 0-10
	int type = static_cast<int>(randomValue);

	switch (type) {
	case 0: return sf::Color(155, 176, 255);
	case 1: return sf::Color(170, 191, 255);
	case 2: return sf::Color(202, 215, 255);
	case 3: return sf::Color(248, 247, 255);
	case 4: return sf::Color(255, 244, 234);
	case 5: return sf::Color(255, 210, 161);
	case 6: return sf::Color(255, 204, 111);
	default: return sf::Color::White;
	}
}
}