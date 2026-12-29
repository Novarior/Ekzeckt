#pragma once

#include <memory>
#include <string>
#include <SFML/Graphics.hpp>

struct ComponentData {
	std::shared_ptr<sf::Font> font;
	sf::Vector2f position;
	sf::Vector2f size;
	unsigned characterSize;
	bool isActive;
	bool isVisable;

	ComponentData(sf::Vector2f _position, sf::Vector2f _size,
				  const std::shared_ptr<sf::Font>& _font,
				  unsigned _characterSize, bool _isActive, bool _visable)
		: position(_position), size(_size), font(_font),
		characterSize(_characterSize), isActive(_isActive), 
		isVisable(_visable) {}

	ComponentData& operator=(const ComponentData& right) {
		if (this == &right)
			return *this; // return coz was apply itself

		font = right.font;
		position = right.position;
		size = right.size;
		characterSize = right.characterSize;
		isActive = right.isActive;
		isVisable = right.isVisable;

		return *this;
	}
};