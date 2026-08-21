#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <algorithm>

class DashedCircleShape1: public sf::Drawable, public sf::Transformable {
public:
	DashedCircleShape1(float radius = 100, std::size_t pointCount = 50) {
		m_vertices = sf::VertexArray(sf::PrimitiveType::Lines, pointCount);

		for (size_t step = 0; step < pointCount; step++) {
			const sf::Angle angle = static_cast<float>(step * 2) / static_cast<float>(pointCount * 2) * sf::degrees(360.f) - sf::degrees(90.f);
			auto p0 = sf::Vector2f(radius, radius) + sf::Vector2f(radius, angle);
			m_vertices[step].position = p0;
		}
	}

	sf::Vector2f calculateSpiralPoint(float angle, float radius) {
		float x = radius * std::cos(angle);
		float y = radius * std::sin(angle);

		return sf::Vector2f(x, y);
	}

	void draw(sf::RenderTarget& target, sf::RenderStates states) const override {
		// apply the entity's transform -- combine it with the one that was passed by the caller
		states.transform *= getTransform(); // getTransform() is defined by sf::Transformable

		// apply the texture
		states.texture = nullptr;

		// you may also override states.shader or states.blendMode if you want

		// draw the vertex array
		target.draw(m_vertices, states);
	}

	sf::VertexArray m_vertices;
};