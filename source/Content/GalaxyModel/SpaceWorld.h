#pragma once
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>

#include "SpiralModel.hpp"
#include "StarChunk.h"

class SpaceWorld {
private:
	struct IntRectAreaWithOffset {
		int fromX;
		int fromY;
		int toX;
		int toY;
		int offsetX;
		int offsetY;
	} rArea{0,0,0,0,1,1};

	std::shared_ptr<ModelData> mModelData;
	std::unique_ptr<SpiralModel> spiralModel;

	std::vector<std::vector<Chunk>> mChunks;
	std::vector<StarData> mStarsData;


	void copyStarData();
	void initChunks();
	
	void clear();
public:
	SpaceWorld();
	virtual ~SpaceWorld();

	void initModelSystem();

	const StarData* getClosestStarsToPoint(sf::Vector2f _pos);
	const ModelData& getModelData(){ return *mModelData; }

	void update();
	void updateRenderArea(sf::View _view);
	void updateRenderArea(sf::FloatRect _rect);
	void render(sf::RenderTarget& target);
};

