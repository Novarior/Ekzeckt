#include "DashedCircleShape.hpp"

#include <SFML/System/Angle.hpp>

DashedCircleShape::DashedCircleShape(float radius, std::size_t pointCount):m_radius(radius), m_pointCount(pointCount) {
	update();
}

void DashedCircleShape::setRadius(float radius) {
	m_radius = radius;
	update();
}

float DashedCircleShape::getRadius() const {
	return m_radius;
}

void DashedCircleShape::setPointCount(std::size_t count) {
	m_pointCount = count;
	update();
}

std::size_t DashedCircleShape::getPointCount() const {
	return m_pointCount;
}

sf::Vector2f DashedCircleShape::getPoint(std::size_t index) const {
	const sf::Angle angle = static_cast<float>(index * 2) / static_cast<float>(m_pointCount * 2) * sf::degrees(360.f) - sf::degrees(90.f);
	return  sf::Vector2f(m_radius, m_radius) + sf::Vector2f(m_radius, angle);
}

sf::Vector2f DashedCircleShape::getGeometricCenter() const {
	return {m_radius, m_radius};
}

void DashedCircleShape::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	// apply the entity's transform -- combine it with the one that was passed by the caller
	states.transform *= getTransform(); // getTransform() is defined by sf::Transformable

	// apply the texture
	states.texture = nullptr;

	// draw the vertex array
	target.draw(m_vertices, states);
}

void DashedCircleShape::update() {
	const std::size_t count = getPointCount();

	m_vertices.resize(count ); // + 2 for center and repeated first point

	// Position
	for (std::size_t i = 0; i < count; ++i)
		m_vertices[i ].position = getPoint(i);

	// Update the bounding rectangle
	m_insideBounds = m_vertices.getBounds();

}