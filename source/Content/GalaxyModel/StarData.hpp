#pragma once
#ifndef MODEL_STAR_DATA_HPP
#define MODEL_STAR_DATA_HPP
#include <SFML/System.hpp>
#include <sstream>

// basic spec star by temperature O, B, A, F, G, K, M.
// temp by spec (K - Kelvin)
/*
| Тип                   |  Маса, `M☉`	|  Приблизна температура  |
| --------------------- | ------------- | ----------------------: |
| 🔵 O-тип				|  16   – 100+  |      30'000 – 50'000+ K |
| 🔵 B-тип				|  2.1  – 16	|      10'000 –  30'000 K |
| ⚪ A-тип				|  1.4  – 2.1	|      7'400  –  10'000 K |
| ⚪ F-тип				|  1.05 – 1.4	|      6'000  –   7'400 K |
| 🟡 G-тип (як Сонце)	|  0.8  – 1.05	|      5'000  –   6'000 K |
| 🟠 K-тип				|  0.5  – 0.8	|      3'800  –   5'000 K |
| 🔴 Червоні карлики	|  0.08 – 0.5	|      2'500  –   3'800 K |

	const char* spec[7] = {"O", "B", "A", "F", "G", "K", "M"};
	const char* type[4] = {"Main Sequence", "Giant", "Dwarf", "Supergiant"};

	const std::string getDataAsString() {
		std::stringstream buf;
		buf << "\nStar Data:\n\tPosition: " << position.x << " x " << position.y
			<< "\n\tTemperature: " << temperature << "K\n\tMass: " << mass
			<< "\n\tStellar classification: ";

		if (spectralClass < 7 ? buf << spec[spectralClass] : buf << "Unknown");
		buf << "\n\tType: ";
		if (starType < 4 ? buf << type[starType] : buf << "Unknown");
		buf << "\n\tRadius: " << radius << "\n\tCoeff G: " << gravCoefficient
			<< "\n\tSystem is: ";
		if (isBinary ? buf << "Binary" : buf << "Unbinary");
		buf << "\n\tPlanets: ";
		if (hasCompanion ? buf << "Exist" : buf << "Not exist");
		return buf.str();

*/
struct StarData {
	sf::Vector2f position = {0, 0};
	uint16_t temperature = 0;	// temperature in K - Kelvin
	uint8_t spectralClass = 0;	// Stellar classification (O, B, A, F, G, K, M)
	uint8_t starType = 0;		// 0=MainSequence, 1=Giant, 2=Dwarf, 3=Supergiant
	uint8_t luminosity = 0;

	bool isBinary = false;		// Is part of binary star system
	bool hasCompanion = false;	// Has planetary system
	float radius = 0.f;			// radius (same as size)
	float mass = 1.f;			// Mass relative to Sun M☉ = 1.f
	float gravRadius = 0.f;
	float gravCoefficient = 0.f;
};

#endif // MODEL_STAR_DATA_HPP