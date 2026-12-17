#include <algorithm>

#include "SpaceWorld.h"
#include "../../core/math/mathLib.hpp"

void SpaceWorld::initSun() {}

void SpaceWorld::InitPlanets() {}

void SpaceWorld::initMetheorBelt() {}

void SpaceWorld::initBackground() {}

void SpaceWorld::clear() {


}

SpaceWorld::SpaceWorld() {}

SpaceWorld::~SpaceWorld() {}

bool SpaceWorld::initSolarSystem(StarData* _data) {
	if (!_data)
		return false;
	// randd generator
	float posSeed = _data->position.x + _data->position.y;
	posSeed = std::round(posSeed * 100000.0f) / 100000.0f;
	uint64_t seed = mmath::splitmix64(static_cast<uint64_t>(posSeed));
	std::mt19937 generator(seed);

	// solar variabless
	float S0 = (_data->radius + 1.f) * 100.f;
	sf::Vector2f sunpos = sf::Vector2f(-S0, -S0);

	// data for formation 
	std::uniform_real_distribution<float> angleDist(0.f, 360.f);
	std::uniform_real_distribution<float> radiusDist(S0 * 1.25f, S0 * 2.25f);
	std::uniform_int_distribution<int> platedDist(0, 8);
	auto planetCount = platedDist(generator);
	float layeredRadius = S0;


	sf::CircleShape sunproto;
	if (!_data->isBinary) { //init one central sun
		sunproto.setRadius(S0);
		sunproto.setPosition(sunpos);
		sunproto.setFillColor(sf::Color::White); // coz its well be colored with a shader
	} else { // for two or more
		// todo: add later
	}
	sun.push_back(sunproto);

	for (int i = 0; i <= planetCount; i++) {
		sf::Color halfgray(255, 255, 255, 100);
		layeredRadius *= 0.90f;
		layeredRadius += radiusDist(generator);
		sf::CircleShape circle(layeredRadius, 64);
		circle.setPosition({-layeredRadius , -layeredRadius});
		circle.setFillColor(sf::Color::Transparent);
		circle.setOutlineThickness(1.f);
		circle.setOutlineColor(halfgray);
		orbits.push_back(circle);
		float angle = angleDist(generator);

		sf::Vector2f radiusPlanet(10.f, 10.f);

		sf::CircleShape planet(radiusPlanet.x, 64);
		planet.setPosition(sf::Vector2f(layeredRadius, sf::degrees(angle)) - radiusPlanet);
		planet.setFillColor(halfgray);
		planets.push_back(planet);
	}
	layeredRadius *= 0.90f;
	layeredRadius += radiusDist(generator);

	dashedOrbit = DashedCircleShape(layeredRadius, 128);
	return true;
}

void SpaceWorld::update() {}

void SpaceWorld::render(sf::RenderTarget& target) {
	for (auto& it : orbits)
		target.draw(it);
	target.draw(dashedOrbit);
	for (auto& it : planets)
		target.draw(it);
	for (auto& it : sun)
		target.draw(it);
}
