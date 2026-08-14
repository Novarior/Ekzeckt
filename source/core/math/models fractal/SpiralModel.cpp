#include "SpiralModel.hpp"

#include <random>

SpiralModel::SpiralModel(ModelData* data):mData(data) {
	regenerateSpiral();
}

SpiralModel::~SpiralModel() {
	clearModel();
}

void SpiralModel::clearModel() {
	mPointStar.clear();
	mStarPlus.clear();
	mPointStarArm.clear();
}

void SpiralModel::regenerateSpiral() {
	clearModel();

	mPointStar = sf::VertexArray(sf::PrimitiveType::Points, mData->starCount);
	mPointStarArm = sf::VertexArray(sf::PrimitiveType::Points, mData->spiralArms * mData->spiralStarsOnArm);
	mStarPlus = sf::VertexArray(sf::PrimitiveType::Lines, mData->starCount * 4);

	generateArmStars();
	generateStars();
	initShapes();

	cleanupCoreRadius();
}
/*	// TODO LIST:
	1. make uniq color maker for points
	2. create prototype of solar
*/
sf::Color SpiralModel::getArmColor(float normalizedIntensity) const {
	// Градієнт кольорів для рукавів: червоний -> помаранчевий -> жовтий -> білий
	if (normalizedIntensity < 0.3f) {
		return sf::Color(200, 50, 50, 200);		// Темне червоне
	} else if (normalizedIntensity < 0.6f) {
		return sf::Color(255, 140, 50, 180);	// Помаранчеве
	} else if (normalizedIntensity < 0.85f) {
		return sf::Color(255, 220, 100, 160);	// Жовтаво-біле
	} else {
		return sf::Color(255, 255, 200, 140);	// Світле біле
	}
}

sf::Color SpiralModel::getStarColor(float randomValue) const {
	// Різні типи зірок залежно від температури
	// randomValue: 0.0f - 1.0f
	randomValue = randomValue * 10.0f; // Перетворюємо в 0-10
	int type = static_cast<int>(randomValue);

	switch (type) {
	case 0:
	case 1:
		// Сині масивні зірки (10%)
		return sf::Color(100, 180, 255, 255);
	case 2:
	case 3:
	case 4:
		// Білі гарячі зірки (30%)
		return sf::Color(255, 255, 255, 255);
	case 5:
	case 6:
	case 7:
		// Жовті сонячні зірки (30%)
		return sf::Color(255, 240, 100, 255);
	case 8:
		// Помаранчеві кулі (10%)
		return sf::Color(255, 150, 80, 255);
	case 9:
		// Червоні карлики (10%)
		return sf::Color(200, 80, 60, 200);
	default:
		return sf::Color::White;
	}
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
	std::uniform_real_distribution<float> angleDist(0.f, 2.f * 3.14159f);
	std::uniform_real_distribution<float> radiusDist(mData->CoreRadius, mData->galaxyRadius);
	std::uniform_real_distribution<float> armWeightDist(0.f, 1.f);
	std::uniform_real_distribution<float> starTypeDist(0.f, 1.f);
	std::uniform_int_distribution<int> alphaDist(100, 255);
	std::uniform_real_distribution<float> spreadOnArm(-mData->spiralArmsWigth, mData->spiralArmsWigth);

	uint32_t pointIndex = 0;
	uint32_t plusIndex = 0;
	const float plusSize = 3.f;
	const float armAttraction = 0.01f;
	float armAngelOffset = 360.f / mData->spiralArms;

	for (uint16_t arm = 0; arm < mData->spiralArms; ++arm) {

		float armOffset = (arm * armAngelOffset) * 3.14159f / 180.f;
		float angle = 0.f;
		for (uint32_t i = 0; i < mData->spiralStarsOnArm; ++i) {


			//if (armWeightDist(generator) < armAttraction) {
			float angle = angleDist(generator);
			float radius = radiusDist(generator);
			sf::Vector2f point = calculateSpiralPoint(angle, mData->CoreRadius);

			sf::Vector2f starPos(
				point.x * std::cos(armOffset) - point.y * std::sin(armOffset),
				point.x * std::sin(armOffset) + point.y * std::cos(armOffset)
			);

			//Spread on arm
			float offsetDist = spreadOnArm(generator);
			starPos.x += offsetDist * std::cos(armOffset + radius);
			starPos.y += offsetDist * std::sin(armOffset + radius);



			float distFromCenter = std::sqrt((starPos.x * starPos.x) + (starPos.y * starPos.y));
			uint8_t alpha = static_cast<uint8_t>(alphaDist(generator) * (1.f - distFromCenter / mData->galaxyRadius * 0.5f));

			// Отримуємо колір зірки передавши float
			sf::Color starColor = getStarColor(starTypeDist(generator));
			starColor.a = alpha;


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
		}
	}
}

void SpiralModel::generateStars() {
	std::mt19937 generator(mData->seed + 1);
	std::uniform_real_distribution<float> angleDist(0.f, 2.f * 3.14159f);
	std::uniform_real_distribution<float> radiusDist(mData->CoreRadius, mData->galaxyRadius);
	std::uniform_real_distribution<float> armWeightDist(0.f, 1.f);
	std::uniform_real_distribution<float> starTypeDist(0.f, 1.f);
	std::uniform_int_distribution<int> alphaDist(100, 255);

	uint32_t pointIndex = 0;
	uint32_t plusIndex = 0;
	const float plusSize = 3.f;
	const float armAttraction = 0.01f;

	for (uint32_t i = 0; i < mData->starCount; ++i) {
		sf::Vector2f starPos;

		//if (armWeightDist(generator) < armAttraction) {
		//	float angle = angleDist(generator);
		//	float radius = radiusDist(generator);
		//	starPos = calculateSpiralPoint(angle, mData->CoreRadius);

		//	std::normal_distribution<float> offsetDist(0.f, mData->spiralArmsWigth / 2.f);
		//	starPos.x += offsetDist(generator);
		//	starPos.y += offsetDist(generator);
		//} else {
		float angle = angleDist(generator);
		float radius = radiusDist(generator);
		starPos.x = radius * std::cos(angle);
		starPos.y = radius * std::sin(angle);


		float distFromCenter = std::sqrt((starPos.x * starPos.x) + (starPos.y * starPos.y));
		uint8_t alpha = static_cast<uint8_t>(alphaDist(generator) * (1.f - distFromCenter / mData->galaxyRadius * 0.5f));

		// Отримуємо колір зірки передавши float
		sf::Color starColor = getStarColor(starTypeDist(generator));
		starColor.a = alpha;

		if (pointIndex < mData->starCount) {
			mPointStar[pointIndex].position = starPos;
			mPointStar[pointIndex].color = starColor;
			pointIndex++;
		}

		if (armWeightDist(generator) < 0.1f && plusIndex + 3 < mData->starCount * 4) {
			mStarPlus[plusIndex].position = sf::Vector2f(starPos.x - plusSize, starPos.y);
			mStarPlus[plusIndex].color = starColor;
			plusIndex++;

			mStarPlus[plusIndex].position = sf::Vector2f(starPos.x + plusSize, starPos.y);
			mStarPlus[plusIndex].color = starColor;
			plusIndex++;

			mStarPlus[plusIndex].position = sf::Vector2f(starPos.x, starPos.y - plusSize);
			mStarPlus[plusIndex].color = starColor;
			plusIndex++;

			mStarPlus[plusIndex].position = sf::Vector2f(starPos.x, starPos.y + plusSize);
			mStarPlus[plusIndex].color = starColor;
			plusIndex++;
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
		float distFromCenter = std::sqrt(
			vertex.position.x * vertex.position.x +
			vertex.position.y * vertex.position.y
		);

		// If star is inside CoreRadius, move it outside
		if (distFromCenter < mData->CoreRadius && distFromCenter > 0.0f) {
			// Normalize the position vector (get direction from center)
			float normalizedX = 5000 / vertex.position.x / distFromCenter;
			float normalizedY = 5000 / vertex.position.y / distFromCenter;

			// Move the star to CoreRadius boundary (or slightly beyond)
			vertex.position.x = normalizedX * mData->CoreRadius;
			vertex.position.y = normalizedY * mData->CoreRadius;
		}
	}
}

void SpiralModel::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	states.transform *= getTransform();
	states.texture = NULL;

	// Рисуємо в порядку: пил та газ -> рукава -> зірки
	target.draw(mPointStarArm);
	target.draw(mPointStar);
	target.draw(mStarPlus);
	target.draw(sBlackHole, states);
	//	target.draw(sBlackHole);

}