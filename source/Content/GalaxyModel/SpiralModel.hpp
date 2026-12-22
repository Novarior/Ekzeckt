#pragma once

#ifndef MODEL_SPIRAL_HPP
#define MODEL_SPIRAL_HPP

#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/GpuPreference.hpp>

#include "StarChunk.h"
#include "StarData.hpp"
#include <random>
#include <memory>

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

class SpiralModel {
private:
	sf::VertexArray mPointStarArm;
	sf::CircleShape sBlackHole;
	std::vector<StarData> vStarsData;

	std::shared_ptr<ModelData> mData;

	sf::Vector2f calculateSpiralPoint(float angle, float radius) const;
	
	void generateArmStars();
	void initShapes();
	void cleanupCoreRadius();
	void sortByMass(sortMode _m);

	// Salpeter initial mass function, IMF
	// return a how much sollar mass we get 
	float SalpeterIMF(std::mt19937& gen, float minMass, float maxMass);

	void clearModel();
public:
	SpiralModel(std::shared_ptr<ModelData> data);
	virtual ~SpiralModel();

	void updateModelData(std::shared_ptr<ModelData> _data);
	std::shared_ptr<ModelData> getModelData();

	std::vector<StarData>& getStars();
	const sf::VertexArray& getStarsArray();

	void regenerateSpiral();
};

#endif // MODEL_SPIRAL_HPP