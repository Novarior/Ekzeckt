#pragma once
#include <SFML/System/Vector2.hpp>

const sf::Vector2<float> gStar_main_box[] = {
	// around box
	{-1.f, -1.f},	{0.f, -1.f},	{1.f, -1.f},
	{-1.f, 0.f},					{1.f, 0.f},
	{-1.f, 1.f},	{0.f, 1.f},		{1.f, 1.f}
};

const sf::Vector2<float> gStar_main_rays[] = {
	{-2.f, -2.f},	{-3.f, -3.f},	// top left
	{2.f, -2.f},	{3.f, -3.f},	// top right
	{2.f, 2.f},		{3.f, 3.f},		// botom right 
	{-2.f, 2.f},	{-3.f, 3.f},	// bottom left
};

const sf::Vector2<float> gStarOffset_1[] = {
	// top			// bot			// right		// left	
	{0.f, -2.f},	{0.f, 2.f},		{2.f, 0.f},		{-2.f, 0.f},
	{0.f, -3.f},	{0.f, 3.f},		{3.f, 0.f},		{-3.f, 0.f},
	{0.f, -4.f},	{0.f, 4.f},		{4.f, 0.f},		{-4.f, 0.f},
	{0.f, -5.f},	{0.f, 5.f},		{5.f, 0.f},		{-5.f, 0.f},
	{0.f, -7.f},	{0.f, 7.f}									
};

const sf::Vector2<float> gStarOffset_2[] = {
	// top			// bot			// right		// left	
	{0.f, -2.f},	{0.f, 2.f},		{2.f, 0.f},		{-2.f, 0.f},
	{0.f, -3.f},	{0.f, 3.f},		
	{0.f, -4.f},	{0.f, 4.f},		{4.f, 0.f},		{-4.f, 0.f}
};

const sf::Vector2<float> gStarOffset_3[] = {
	{-2.f, -2.f},					// top left
	{2.f, -2.f},					// top right
	{2.f, 2.f},						// botom right 
	{-2.f, 2.f},					// bottom left

	// top			// bot			// right		// left	
	{0.f, -2.f},	{0.f, 2.f},		{2.f, 0.f},		{-2.f, 0.f},
	{0.f, -3.f},	{0.f, 3.f},		{3.f, 0.f},		{-3.f, 0.f}
};