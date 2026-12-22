#include "SolarMapView.hpp"

#include "../../core/dataCollector/_man_Fonts.hpp"
#include "../../core/math/mathUtils.hpp"

void SolarMapView::clear() {
	sun.clear();
	orbits.clear();
	planets.clear();
}

SolarMapView::SolarMapView():
	tLabelText(*FontManager::getFont(FontID::FONT_GAMEF_01), "A", 60U),
	tName(*FontManager::getFont(FontID::FONT_DEBUG), "A", 20U) {}


void SolarMapView::setupSolarData(std::weak_ptr<StarData> _data) {
	data = _data;
}

const bool SolarMapView::initView(sf::Vector2u _winSize) {
	clear();
	auto t = data.lock();
	auto wsize = sf::Vector2f(_winSize);
	auto center = wsize / 2.f;
	auto x1y1 = sf::Vector2f(mmath::p2pX(1.f, wsize.x), mmath::p2pX(1.f, wsize.y));
	try {
		shpBackground.setFillColor(sf::Color(5, 10, 15));
		shpBackground.setSize(wsize);
		tName.setPosition(x1y1);
		tName.setOutlineThickness(-2.f);
		tName.setOutlineColor(sf::Color(0, 15, 20, 20));
		tName.setFillColor(sf::Color(24, 43, 62));

		if (!t) {
			tName.setString("unknown ID");
			tLabelText.setString("System Not Initialised...");

			auto& labelrect = tLabelText.getGlobalBounds();
			tLabelText.setPosition(center - (labelrect.size / 2.f));
			tLabelText.setOutlineThickness(-2.f);
			tLabelText.setOutlineColor(sf::Color::Black);
			tLabelText.setFillColor(sf::Color(120, 130, 140));

			solarSystemExist = false;
		} else { // iff data exist
			auto posSeed = t->position.x + t->position.y;
			posSeed = std::round(posSeed * 100000.0f) / 100000.0f;
			uint64_t seed = mmath::splitmix64(static_cast<uint64_t>(posSeed));

			std::mt19937 generator(seed);
			auto S0 = std::log(t->radius + 1.f) * 100.f;
			if (S0 > 50.f) S0 = 50.f;

			auto sunpos = sf::Vector2f(center.x - S0, center.y - S0);
			sf::CircleShape sunproto;
			if (!t->isBinary) { //init one central sun
				sunproto.setRadius(S0);
				sunproto.setPosition(sunpos);
				sunproto.setFillColor(sf::Color::White); // coz its weel be colored with a shader
			} else { // for two or more
				// todo: add later
			}
			sun.push_back(sunproto);

			// data for formation 
			std::uniform_real_distribution<float> angleDist(0.f, 360.f);
			std::uniform_real_distribution<float> radiusDist(S0 * 1.25f, S0 * 2.25f);
			std::uniform_int_distribution<int> platedDist(0, 8);
			auto planetCount = platedDist(generator);
			float layeredRadius = S0;

			for (int i = 0; i <= planetCount; i++) {
				sf::Color halfgray(255, 255, 255, 100);
				layeredRadius *= 0.90f;
				layeredRadius += radiusDist(generator);
				sf::CircleShape circle(layeredRadius, 64);
				circle.setPosition({center.x - layeredRadius , center.y - layeredRadius});
				circle.setFillColor(sf::Color::Transparent);
				circle.setOutlineThickness(1.f);
				circle.setOutlineColor(halfgray);
				orbits.push_back(circle);
				float angle = angleDist(generator);

				sf::Vector2f radiusPlanet(10.f, 10.f);

				sf::CircleShape planet(radiusPlanet.x, 64);
				planet.setPosition(center + sf::Vector2f(layeredRadius, sf::degrees(angle)) - radiusPlanet);
				planet.setFillColor(halfgray);
				planets.push_back(planet);


			}
			dashedOrbit = DashedCircleShape(0, 32);
			solarSystemExist = true;
			return true;
		}


	} catch (std::exception& e) {

	}
	return false;

}

const bool SolarMapView::isDataExist() const {
	return !data.expired();
}

const bool SolarMapView::isVisable() const { return isVisabel; }
void SolarMapView::togleVIsable() { isVisabel = !isVisabel; }

void SolarMapView::prepareShader(sf::Shader& shader) {
	auto t = data.lock();
	if (!t)
		return;

	auto resolution = shpBackground.getSize();
	float  cr_rad = t->radius * 100.f;
	size_t arrsize = planets.size();
	std::vector<sf::Glsl::Vec2>posArray;

	for (const auto& planet : planets) {
		posArray.push_back(sf::Glsl::Vec2(planet.getPosition()));
	}
	auto arraySize = int(posArray.size());
	auto sunpos = sun.data()->getGeometricCenter();

	shader.setUniform("iResolution", resolution);
	// sun
	shader.setUniform("iSunColor ", sunpos);
	shader.setUniform("iSunPos", sunpos);
	shader.setUniform("iSunRadius", cr_rad);
	// platets 
	shader.setUniform("iPosArrayLen", arraySize);
	shader.setUniform("iPlanetRadius", arraySize);
	shader.setUniformArray("iPlanetPosArray", posArray.data(), arraySize);

}

void SolarMapView::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	auto t = data.lock();
	if (t && solarSystemExist) {
		target.draw(shpBackground);
		target.draw(tName);

		for (auto& it : orbits)
			target.draw(it);
		target.draw(dashedOrbit);
		for (auto& it : planets)
			target.draw(it);
		for (auto& it : sun)
			target.draw(it);
	} else {
		target.draw(shpBackground);
		target.draw(tLabelText);
		target.draw(tName);
	}
}
