#pragma once

constexpr auto SpaceWorldSizeRadius = 150'000;
constexpr auto chunkSize_int_t = 15'000; // px. probably
constexpr auto worldSizeOnChunks = 20; // px. probably
#include <SFML/Graphics.hpp>

struct Chunk: public sf::Drawable {
	sf::Vector2i indexPos{};
	sf::Vector2i worldPos{};
	sf::VertexArray mArray;

	Chunk(sf::Vector2i _pos) {
		indexPos = _pos;
		worldPos = (_pos - sf::Vector2i(10, 10)) * chunkSize_int_t;
	}
	virtual ~Chunk() {
		mArray.clear();
	}

	void addPoint(sf::Vector2f _pos, sf::Color _col) {
		sf::Vertex p;
		p.color = _col;
		p.position = _pos;

		mArray.append(p);
	}

	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const {
		target.draw(mArray);
	}
};
