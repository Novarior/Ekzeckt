#pragma once

#ifndef MODEL_SPIRAL_HPP
#define MODEL_SPIRAL_HPP
#define _USE_MATH_DEFINES
#include "StarData.hpp"

#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <random>
#include <algorithm>
#include <math.h>

enum sortMode {
	LessToGeat,
	GearToLeas
};
struct ModelData {
	uint32_t starCount = 100'000;
	const uint16_t seed = 0;
	const uint16_t spiralArms = 30;		// count arms in our galaxy
	const uint16_t spiralArmStarts = 10000;
	const uint16_t spiralStarsOnArm = 10000;
	const float CoreRadius = 500.f;
	const float spiralArmsWigth = 10000.f;	// arm size
	const float spiralArmCurvature = 90.f;
	const float galaxyRadius = 250'000.f;
};

class SpiralModel:public sf::Drawable, public sf::Transformable {
private:
	sf::VertexArray mPointStar;
	sf::VertexArray mPointStarArm;
	sf::VertexArray mStarPlus;
	sf::CircleShape sBlackHole;
	ModelData* mData;

	std::vector<StarData> vStarsData;

	sf::Vector2f calculateSpiralPoint(float angle, float radius) const;
	sf::Color getStarColor(float randomValue) const;

	sf::Color getStarColorByMass(float mass) const;
	unsigned getStarSpecByMass(float mass) const;
	unsigned getStarTemperatureByMass(float mass) const;
	float getRadiusFromMass(float mass) const;
	uint8_t starLuminosity(float radius, unsigned temperature) const;

	void generateArmStars();
	void generateStars();
	void initShapes();

	void cleanupCoreRadius();

	void sortByMass(sortMode _m);

	// Salpeter initial mass function, IMF
	// return a how much sollar mass we get 
	float SalpeterIMF(std::mt19937& gen, float minMass, float maxMass);

public:
	SpiralModel(ModelData* data);
	virtual ~SpiralModel();

	std::vector<StarData>& getStars();

	void clearModel();
	void regenerateSpiral();

	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif // MODEL_SPIRAL_HPP