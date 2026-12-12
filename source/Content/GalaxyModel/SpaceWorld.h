#pragma once
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>

#include "StarData.hpp"
#include "../../GUI/custom_shapes/DashedCircleShape.hpp"

class Planet;
class Sun;
class MetheorBelt;

void background;

class SpaceWorld {
private:
	std::vector<sf::CircleShape> sun;

	std::vector<sf::CircleShape> planets;
	std::vector<sf::CircleShape> orbits;
	DashedCircleShape dashedOrbit;


	void initSun();
	void InitPlanets();
	void initMetheorBelt();
	void initBackground();

	void clear();
public:
	SpaceWorld();
	virtual ~SpaceWorld();

	bool initSolarSystem(StarData* _data);

	void update();
	void render(sf::RenderTarget& target);
};

