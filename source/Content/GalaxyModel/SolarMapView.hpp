#ifndef MAP_SOLAR_VIEW
#define MAP_SOLAR_VIEW
#include <SFML/Graphics.hpp>

#include "../GalaxyModel/StarData.hpp"
#include "../../core/math/mathLib.hpp"
#include "../../GUI/custom_shapes/DashedCircleShape.hpp"

class SolarMapView: public sf::Drawable, public sf::Transformable {
	sf::RectangleShape shpBackground;
	sf::Text tLabelText, tName;
	sf::VertexArray vrOutline;

	// can be two or three sun system
	std::vector<sf::CircleShape> sun;

	std::vector<sf::CircleShape> planets;
	std::vector<sf::CircleShape> orbits;
	DashedCircleShape dashedOrbit;

	StarData* data;

	bool isVisabel = false;
	bool solarSystemExist = false;

	void clear();

public:
	SolarMapView();
	virtual ~SolarMapView() { clear(); }

	void setupSolarData(StarData* _data);
	const bool initView(sf::Vector2u _winSize);
	const bool isDataExist() const;
	const bool isVisable() const;
	void togleVIsable();


	void prepareShader(sf::Shader& shader);
	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
#endif