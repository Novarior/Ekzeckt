#include "SpiralModel.hpp"


void SpiralModel::sortByMass(sortMode _m) {
	if (_m == LessToGeat)
		std::sort(vStarsData.begin(), vStarsData.end(), [](StarData& a, StarData& b) {return a.luminosity < b.luminosity; });
	else
		std::sort(vStarsData.begin(), vStarsData.end(), [](StarData& a, StarData& b) {return a.luminosity > b.luminosity; });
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

SpiralModel::SpiralModel(ModelData* data):mData(data) {
	regenerateSpiral();
}

SpiralModel::~SpiralModel() {
	clearModel();
}

std::vector<StarData>& SpiralModel::getStars() { return vStarsData; }

void SpiralModel::clearModel() {
	mPointStar.clear();
	mStarPlus.clear();
	mPointStarArm.clear();
	vStarsData.clear();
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
	sortByMass(GearToLeas);
}
/*	// TODO LIST:
	1. make uniq color maker for points
	2. create prototype of solar
*/

sf::Color SpiralModel::getStarColor(float randomValue) const {
	// Різні типи зірок залежно від температури
	// randomValue: 0.0f - 1.0f
	randomValue = randomValue * 6.0f; // Перетворюємо в 0-10
	int type = static_cast<int>(randomValue);

	switch (type) {
	case 0:
		return sf::Color(155, 176, 255);
	case 1:
		return sf::Color(170, 191, 255);
	case 2:
		return sf::Color(202, 215, 255);
	case 3:
		return sf::Color(248, 247, 255);
	case 4:
		return sf::Color(255, 244, 234);
	case 5:
		return sf::Color(255, 210, 161);
	case 6:
		return sf::Color(255, 204, 111);
	default:
		return sf::Color::White;
	}
}

sf::Color SpiralModel::getStarColorByMass(float mass) const {
	if (mass < 0.5f) return sf::Color(255, 185, 113);
	else if (mass < 0.8f) return sf::Color(255, 221, 186);
	else if (mass < 1.05f) return sf::Color(255, 239, 228);
	else if (mass < 1.4f) return sf::Color(250, 246, 255);
	else if (mass < 2.1f) return sf::Color(217, 225, 255);
	else if (mass < 16.f) return sf::Color(171, 193, 255);
	else  return sf::Color(156, 182, 255);
}
unsigned SpiralModel::getStarSpecByMass(float mass) const {
	if (mass < 0.5f) return 0;
	else if (mass < 0.8f) return 1;
	else if (mass < 1.05f) return 2;
	else if (mass < 1.4f) return 3;
	else if (mass < 2.1f) return 4;
	else if (mass < 16.f) return 5;
	else return 6;
}

unsigned SpiralModel::getStarTemperatureByMass(float mass) const {
	return unsigned(5800 * std::pow(mass, 0.55f));
}

float SpiralModel::getRadiusFromMass(float mass) const {
	return std::pow(mass, 0.8f);
}

uint8_t SpiralModel::starLuminosity(float radius, unsigned temperature) const {
	// Calculate raw luminosity using Stefan-Boltzmann law
	double sigma = 5.670374419e-8;
	float lum = 4 * M_PI * std::pow(radius, 2) * sigma * std::pow(temperature, 4);
	// Apply logarithmic scaling to compress huge range into manageable values
	// log10 helps because luminosity spans many orders of magnitude
	float logLum = std::log(std::max(lum, 1e-10f));  // Avoid log(0)

	// Map to 0-255 range
	// Sun's luminosity ≈ 3.828e26 W, so log10(Sun_lum) ≈ 26.58
	// Typical star range: 10^23 to 10^31 W (log: 23-31)
	// Normalize to 0.0-1.0 range
	float normalized = (logLum - 10.f) / 15.f;  // Adjust based on expected range
	normalized = std::clamp(normalized, 0.3f, 1.f);

	return static_cast<uint8_t>(normalized * 255.f);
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
	float massstar = 0.f; massstar = SalpeterIMF(generator, 0.08, 150);
	uint8_t lum = 0;

	for (uint16_t arm = 0; arm < mData->spiralArms; ++arm) {

		float armOffset = (arm * armAngelOffset) * 3.14159f / 180.f;
		float angle = 0.f;
		for (uint32_t i = 0; i < mData->spiralStarsOnArm; ++i) {
			// get mass star for next movement
			massstar = SalpeterIMF(generator, 0.08, 200);
			buffdata.mass = massstar;
			buffdata.temperature = getStarTemperatureByMass(massstar);
			buffdata.radius = getRadiusFromMass(massstar);
			buffdata.spectralClass = getStarSpecByMass(massstar);

			// calc pos on space
			float angle = angleDist(generator);
			float radius = radiusDist(generator);
			sf::Vector2f point = calculateSpiralPoint(angle, mData->CoreRadius);

			sf::Vector2f starPos(point.x * std::cos(armOffset) - point.y * std::sin(armOffset),
								 point.x * std::sin(armOffset) + point.y * std::cos(armOffset));

			//Spread on arm
			float offsetDist = spreadOnArm(generator);
			starPos.x += offsetDist * std::cos(armOffset + radius);
			starPos.y += offsetDist * std::sin(armOffset + radius);

			buffdata.position = starPos;

			float distFromCenter = std::sqrt((starPos.x * starPos.x) + (starPos.y * starPos.y));
			uint8_t alpha = static_cast<uint8_t>(alphaDist(generator) * (1.f - distFromCenter / mData->galaxyRadius * 0.5f));

			// Отримуємо колір зірки передавши float
			sf::Color starColor = getStarColorByMass(massstar);
			lum = starLuminosity(buffdata.radius, buffdata.temperature);
			starColor.a = lum;
			buffdata.luminosity = lum;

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
			//vPositionStars.push_back(starPos);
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
			//vPositionStars.push_back(starPos);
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
			float normalizedX = (vertex.position.x / distFromCenter);
			float normalizedY = (vertex.position.y / distFromCenter);

			// Move the star to CoreRadius boundary (or slightly beyond)
			vertex.position.x = normalizedX * mData->CoreRadius + vertex.position.x * 2.5f;
			vertex.position.y = normalizedY * mData->CoreRadius + vertex.position.y * 2.5f;
		}
	}
}

void SpiralModel::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	states.transform *= getTransform();
	states.texture = NULL;

	// Рисуємо в порядку: пил та газ -> рукава -> зірки
	target.draw(mPointStarArm);
	//target.draw(mPointStar);
	target.draw(mStarPlus);
	target.draw(sBlackHole, states);
}
