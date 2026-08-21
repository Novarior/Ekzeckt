#include "SolarMapView.hpp"
#include "../../core/dataCollector/_man_Fonts.hpp"

SolarMapView::SolarMapView():
	tLabelText(*FontManager::getFont(FontID::FONT_GAMEF_01), "A", 60U),
	tName(*FontManager::getFont(FontID::FONT_DEBUG), "A", 10U),
	data(nullptr) {}

SolarMapView::~SolarMapView() {}

void SolarMapView::setupSolarData(StarData* _data) {}

const bool SolarMapView::initView(sf::Vector2u _winSize) {
	auto wsize = sf::Vector2f(_winSize);
	auto x1y1 = sf::Vector2f(
		mmath::p2pX(1.f, wsize.x),
		mmath::p2pX(1.f, wsize.y)
	);
	auto center = sf::Vector2f(
		mmath::p2pX(50.f, wsize.x),
		mmath::p2pX(50.f, wsize.y)
	);
	try {


	if (!data) {
		shpBackground.setFillColor(sf::Color(5, 10, 15));
		shpBackground.setSize(wsize);

		tName.setPosition(x1y1);
		tName.setString("unknown ID");
		tName.setOutlineThickness(-2.f);
		tName.setOutlineColor(sf::Color(0, 15, 20, 20));
		tName.setFillColor(sf::Color(24, 43, 62));

		tLabelText.setString("System Not Initialised...");
		auto& labelrect = tLabelText.getGlobalBounds();
		tLabelText.setPosition(center - (labelrect.size / 2.f));
		tLabelText.setOutlineThickness(-2.f);
		tLabelText.setOutlineColor(sf::Color::Black);
		tLabelText.setFillColor(sf::Color(140, 130, 140));

		//tLabelText
	} else {

	}

	
	}
	catch (std::exception& e) {

	}
	return false;

}

const bool SolarMapView::isVisable() const { return isVisabel; }
void SolarMapView::togleVIsable() { isVisabel = !isVisabel; }

void SolarMapView::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(shpBackground);
	target.draw(tLabelText);
	target.draw(tName);
}
