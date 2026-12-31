#include <algorithm>
#include <cmath>

#include "SpaceWorld.h"
#include <iostream>
#include "../../core/math/mathLib.hpp"

void SpaceWorld::clear() {
	for (auto& itX : mChunks)
		itX.clear();
	mChunks.clear();
	mStarsData.clear();
	spiralModel.reset();
}

void SpaceWorld::initChunks() {
	mChunks.resize(worldSizeOnChunks);

	for (int x = 0; x < worldSizeOnChunks; x++)
		mChunks[x].reserve(worldSizeOnChunks);

	for (int x = 0; x < worldSizeOnChunks; x++)
		for (int y = 0; y < worldSizeOnChunks; y++)
			mChunks[x].push_back(Chunk(sf::Vector2i(x, y)));
}

void SpaceWorld::copyStarData() {
	auto& cp = spiralModel->getStars();
	mStarsData.assign(cp.begin(), cp.end());
}

SpaceWorld::SpaceWorld() {
	mModelData = std::make_shared<ModelData>();
	spiralModel = std::make_unique<SpiralModel>(mModelData);

	copyStarData();
	initChunks();
}

SpaceWorld::~SpaceWorld() {
	clear();
}

void SpaceWorld::initModelSystem() {
	// copy data drom model to world
	auto& starsArray = spiralModel->getStarsArray();
	auto size = starsArray.getVertexCount();
	auto sizelim = worldSizeOnChunks - 1;
	auto halfsizeWorld = worldSizeOnChunks / 2;

	for (size_t it = 0; it < size; it++) {
		auto starPos = starsArray[it].position;
		auto color = starsArray[it].color;
		auto chunkID = sf::Vector2i(halfsizeWorld + starPos.x / chunkSize_int_t,
									halfsizeWorld + starPos.y / chunkSize_int_t);

		chunkID.x = (chunkID.x < 0) ? 0 : (chunkID.x > sizelim ? sizelim : chunkID.x);
		chunkID.y = (chunkID.y < 0) ? 0 : (chunkID.y > sizelim ? sizelim : chunkID.y);

		mChunks[chunkID.x][chunkID.y].addPoint(starPos, color);
	}
	
	// free mem
	spiralModel.reset();
}

const StarData* SpaceWorld::getClosestStarsToPoint(sf::Vector2f _pos) {
	auto& stars = mStarsData;
	float distance = 0.f;

	auto closest = std::ranges::min_element(stars, {}, [&](const StarData& el1) {
		auto fastsqrt = [](const sf::Vector2f& p1, const sf::Vector2f& p2) {
			auto len = p2 - p1;
			return len.length();
		};
		auto& aPos = el1.position;
		return fastsqrt(aPos, _pos);
	});

	if (closest != stars.end())
		return &(*closest);

	return nullptr;
}

void SpaceWorld::update() {}

void SpaceWorld::updateRenderArea(sf::View _view) {
	auto size = _view.getSize() / static_cast<float>(chunkSize_int_t);
	auto center = _view.getCenter() / static_cast<float>(chunkSize_int_t);
	const float half = worldSizeOnChunks / 2.f;

	// View bounds in chunk coordinates.
	auto pos = center - size / 2.f + sf::Vector2f(half, half);
	auto end = pos + size;

	rArea.fromX = std::clamp(static_cast<int>(std::floor(pos.x)) - rArea.offsetX, 0, worldSizeOnChunks);
	rArea.fromY = std::clamp(static_cast<int>(std::floor(pos.y)) - rArea.offsetY, 0, worldSizeOnChunks);
	rArea.toX = std::clamp(static_cast<int>(std::ceil(end.x)) + rArea.offsetX, 0, worldSizeOnChunks);
	rArea.toY = std::clamp(static_cast<int>(std::ceil(end.y)) + rArea.offsetY, 0, worldSizeOnChunks);
}

void SpaceWorld::updateRenderArea(sf::FloatRect _rect) {
	auto position = _rect.position / static_cast<float>(chunkSize_int_t);
	auto size = _rect.size / static_cast<float>(chunkSize_int_t);

	const float half = worldSizeOnChunks / 2.f;

	// View bounds in chunk coordinates.
	auto pos = position / 2.f + sf::Vector2f(half, half);
	auto end = pos + size;

	rArea.fromX = std::clamp(static_cast<int>(std::floor(pos.x)) - rArea.offsetX, 0, worldSizeOnChunks);
	rArea.fromY = std::clamp(static_cast<int>(std::floor(pos.y)) - rArea.offsetY, 0, worldSizeOnChunks);
	rArea.toX = std::clamp(static_cast<int>(std::ceil(end.x)) + rArea.offsetX, 0, worldSizeOnChunks);
	rArea.toY = std::clamp(static_cast<int>(std::ceil(end.y)) + rArea.offsetY, 0, worldSizeOnChunks);
}

void SpaceWorld::render(sf::RenderTarget& target) {
	for (int x = rArea.fromX; x < rArea.toX; x++)
		for (int y = rArea.fromY; y < rArea.toY; y++)
			target.draw(mChunks[x][y]);
}
