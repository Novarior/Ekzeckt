#include <iostream>
#include <random>
#include <algorithm>

#include "SpiralModel.hpp"
#include "StarMath.hpp"
#include "StarsPixelate.h"

void SpiralModel::sortByMass(sortMode _m) {
	//if (_m == LessToGeat)
	//	std::sort(vStarsData.begin(), vStarsData.end(), [](StarData& a, StarData& b) {return a.luminosity < b.luminosity; });
	//else
	//	std::sort(vStarsData.begin(), vStarsData.end(), [](StarData& a, StarData& b) {return a.luminosity > b.luminosity; });
}

float SpiralModel::SalpeterIMF(std::mt19937& gen, float minMass, float maxMass) {
	const float a = 2.35f;
	const float power = 1.f - a;

	std::uniform_real_distribution<float> dist(0.0f, 1.0f);
	float u = dist(gen);

	float minPow = std::pow(minMass, power);
	float maxPow = std::pow(maxMass, power);

	
	float mass = std::pow(minPow + u * (maxPow - minPow), 1.0f / power);
	return mass;
}

void SpiralModel::clearModel() {
	mPointStarArm.clear();
	vStarsData.clear();
}

SpiralModel::SpiralModel(std::shared_ptr<ModelData> data):mData(data) {
	regenerateSpiral();
}

SpiralModel::~SpiralModel() {
	clearModel();
}

void SpiralModel::updateModelData(std::shared_ptr<ModelData> _data) {
	mData = _data;
}

std::shared_ptr<ModelData> SpiralModel::getModelData() {
	return mData;
}

std::vector<StarData>& SpiralModel::getStars() { return vStarsData; }

const sf::VertexArray& SpiralModel::getStarsArray() {
	return mPointStarArm;
}

void SpiralModel::regenerateSpiral() {
	clearModel();
	mPointStarArm = sf::VertexArray(sf::PrimitiveType::Points, mData->spiralArms * mData->spiralStarsOnArm);
	generateArmStars();
	initShapes();
//	cleanupCoreRadius();
}



sf::Vector2f SpiralModel::calculateSpiralPoint(float angle, float radius) const {
	// Логарифмічна спіраль: r(θ) = a * e^(b * θ)
	// b залежить від кривизни рукава
	float b = mData->spiralArmCurvature / 100.f;
	float r = radius * std::exp(b * angle);

	// Обмежуємо радіус величиною galaxyRadius
	if (r > mData->galaxyRadius) {
		r = mData->galaxyRadius;
	}

	float x = r * std::cos(angle);
	float y = r * std::sin(angle);

	return sf::Vector2f(x, y);
}

void SpiralModel::generateArmStars() { // generate arms from start and "plus stars"
	std::mt19937 generator(mData->seed + 1);
	// data for formation 
	std::uniform_real_distribution<float> angleDist(0.f, 2.f * 3.14159f);
	std::uniform_real_distribution<float> radiusDist(mData->CoreRadius, mData->galaxyRadius);
	std::uniform_real_distribution<float> armWeightDist(0.f, 1.f);
	std::uniform_real_distribution<float> starTypeDist(0.f, 1.f);
	std::uniform_int_distribution<int> alphaDist(100, 255);
	std::uniform_real_distribution<float> spreadOnArm(-mData->spiralArmsWigth, mData->spiralArmsWigth);

	StarData buffdata;

	uint32_t pointIndex = 0;
	uint32_t plusIndex = 0;
	const float plusSize = 3.f;
	const float armAttraction = 0.01f;
	float armAngelOffset = 360.f / mData->spiralArms;
	float massstar = 0.f;
	uint8_t lum = 0;

	sf::IntRect rectOfGeneration{};

	for (uint16_t arm = 0; arm < mData->spiralArms; ++arm) {

		float armOffset = (arm * armAngelOffset) * 3.14159f / 180.f;
		float angle = 0.f;
		for (uint32_t i = 0; i < mData->spiralStarsOnArm; ++i) {
			// get mass star for next movement
			massstar = SalpeterIMF(generator, 0.08f, 200.f);
			buffdata.update(massstar);
			buffdata.starsystem = arm;

			// calc pos on space
			float angle = angleDist(generator);
			float radius = radiusDist(generator);
			sf::Vector2f point = calculateSpiralPoint(angle, mData->CoreRadius);

			sf::Vector2f starPos(point.x * std::cos(armOffset) - point.y * std::sin(armOffset),
								 point.x * std::sin(armOffset) + point.y * std::cos(armOffset));

			// Spread on arm
			float offsetDist = spreadOnArm(generator);
			starPos.x += offsetDist * std::cos(armOffset + radius);
			starPos.y += offsetDist * std::sin(armOffset + radius);

			buffdata.position = starPos;
			if (rectOfGeneration.position.x > starPos.x > 0.f)rectOfGeneration.position.x = starPos.x;
			if (rectOfGeneration.position.y > starPos.y > 0.f)rectOfGeneration.position.y = starPos.y;
			if (starPos.x < rectOfGeneration.size.x <= 0.f) rectOfGeneration.size.x = starPos.x;
			if (starPos.y < rectOfGeneration.size.y <= 0.f) rectOfGeneration.size.y = starPos.y;

			float distFromCenter = std::sqrt((starPos.x * starPos.x) + (starPos.y * starPos.y));
			uint8_t alpha = static_cast<uint8_t>(alphaDist(generator) * (1.f - distFromCenter / mData->galaxyRadius * 0.5f));

			// Отримуємо колір зірки передавши float
			sf::Color starColor = stm::getStarColorByMass(massstar);
			starColor.a = stm::getStarLuminosity(buffdata.radius, buffdata.temperature);

			mPointStarArm[pointIndex].position = starPos;
			mPointStarArm[pointIndex].color = starColor;
			pointIndex++;

			//if (armWeightDist(generator) < 0.1f && plusIndex + 3 < mData->starCount) {
			//	mStarPlus[plusIndex].position = sf::Vector2f(starPos.x - plusSize, starPos.y);
			//	mStarPlus[plusIndex].color = starColor;
			//	plusIndex++;

			//	mStarPlus[plusIndex].position = sf::Vector2f(starPos.x + plusSize, starPos.y);
			//	mStarPlus[plusIndex].color = starColor;
			//	plusIndex++;

			//	mStarPlus[plusIndex].position = sf::Vector2f(starPos.x, starPos.y - plusSize);
			//	mStarPlus[plusIndex].color = starColor;
			//	plusIndex++;

			//	mStarPlus[plusIndex].position = sf::Vector2f(starPos.x, starPos.y + plusSize);
			//	mStarPlus[plusIndex].color = starColor;
			//	plusIndex++;
			//}

			vStarsData.push_back(buffdata);
		}
	}
}

void SpiralModel::initShapes() {
	sBlackHole.setRadius(mData->CoreRadius);
	sBlackHole.setPosition({-mData->CoreRadius,-mData->CoreRadius});
	sBlackHole.setFillColor(sf::Color::White);
}

void SpiralModel::cleanupCoreRadius() {
	for (size_t i = 0; i < mPointStarArm.getVertexCount(); ++i) {
		auto& vertex = mPointStarArm[i];

		// Calculate distance from center (0, 0)
		float distFromCenter = std::sqrt(vertex.position.x * vertex.position.x + vertex.position.y * vertex.position.y);
		// If star is inside CoreRadius, move it outside
		if (distFromCenter < mData->CoreRadius && distFromCenter > 0.0f) {
			// Normalize the position vector (get direction from center)
			auto normalizedX = vertex.position / distFromCenter;
			// Move the star to CoreRadius boundary (or slightly beyond)
			vertex.position = normalizedX * mData->CoreRadius + vertex.position * 2.5f;
			vStarsData[i].position = vertex.position;
		}
	}
}