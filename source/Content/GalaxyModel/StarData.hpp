#pragma once
#ifndef MODEL_STAR_DATA_HPP
#define MODEL_STAR_DATA_HPP
#include <SFML/System.hpp>
#include <sstream>
#include "StarMath.hpp"

// basic spec star by temperature O, B, A, F, G, K, M.
// temp by spec (K - Kelvin)
/*
| Тип					| Маса, `M☉`	| Приблизна температура |
| --------------------- | ------------- | --------------------- |
| 🔵 O-тип				| 16 – 100+		|	30'000 – 50'000+ K	|
| 🔵 B-тип				| 2.1 – 16		|	10'000 – 30'000 K	|
| ⚪ A-тип				| 1.4 – 2.1		|	7'400 – 10'000 K	|
| ⚪ F-тип				| 1.05 – 1.4	|	6'000 – 7'400 K		|
| 🟡 G-тип (як Сонце)	| 0.8 – 1.05	|	5'000 – 6'000 K		|
| 🟠 K-тип				| 0.5 – 0.8		|	3'800 – 5'000 K		|
| 🔴 Червоні карлики	| 0.08 – 0.5	|	2'500 – 3'800 K		|
*/

struct StarData {
	sf::Vector2f position = {0, 0};
	stm::StarSprectralClass spectralClass = stm::StarSprectralClass::CLASS_G;		// Stellar classification (O, B, A, F, G, K, M)
	stm::StarTypeClasification starType = stm::StarTypeClasification::TYPE_MAIN;	// 0=MainSequence, 1=Giant, 2=Dwarf, 3=Supergiant
	uint16_t temperature = 5700;													// temperature in K - Kelvin
	uint8_t luminosity = 200;
	unsigned short starsystem = 0;

	bool isBinary = false;		// Is part of binary star system
	bool hasCompanion = false;	// Has planetary system
	float radius = 1.f;			// radius of Star R☉ 
	float mass = 1.f;			// Mass relative to Sun M☉ = 1.f
	float gravRadius = 0.f;
	float gravCoefficient = 0.f;

	void update(float _mass) {
		mass = _mass;
		temperature = stm::getStarTemperatureByMass(_mass);
		radius = stm::getRadiusFromMass(_mass);

		spectralClass = stm::getSpectralClass(_mass);
		luminosity = stm::getStarLuminosity(_mass, temperature);
	}

	const std::string getStarInformation() {
		std::stringstream ss;
		const char* spec[7] = {"O", "B", "A", "F", "G", "K", "M"};
		const char* type[4] = {"Main Sequence", "Giant", "Dwarf", "Supergiant"};

		ss << "\nStar Data:\n\tPosition: " << position.x << " x " << position.y
			<< "\n\tStar system: " << starsystem
			<< "\n\tTemperature: " << temperature << "K\n\tMass: " << mass
			<< "\n\tStellar classification: ";

		if (spectralClass < 7 ? ss << spec[unsigned(spectralClass)] : ss << "Unknown");
		ss << "\n\tType: ";
		if (starType < 4 ? ss << type[unsigned(starType)] : ss << "Unknown");
		ss << "\n\tRadius: " << radius << "\n\tCoeff G: " << gravCoefficient
			<< "\n\tSystem is: ";
		if (isBinary ? ss << "Binary" : ss << "Unbinary");
		ss << "\n\tPlanets: ";
		if (hasCompanion ? ss << "Exist" : ss << "Not exist");

		return ss.str();

	}
};

#endif // MODEL_STAR_DATA_HPP