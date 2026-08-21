#ifndef MAP_SOLAR_VIEW
#define MAP_SOLAR_VIEW
#include <SFML/Graphics.hpp>

#include "../GalaxyModel/StarData.hpp"
#include "../../core/math/mymath.hpp"

class SolarMapView :public sf::Drawable{
	sf::RectangleShape shpBackground;
	sf::Text tLabelText, tName;
	sf::VertexArray vrOutline;
	StarData* data;

	bool isVisabel = false;

public:
	SolarMapView();
	virtual ~SolarMapView();

	void setupSolarData(StarData* _data);
	const bool initView(sf::Vector2u _winSize);
	const bool isVisable() const;
	void togleVIsable();

	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
}; 

#endif