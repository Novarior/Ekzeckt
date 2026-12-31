#include "selector.hpp"
#include "../../core/math/mathUtils.hpp"

namespace gui {
void Selector::insideUpdate() {
	auto newPos = mData.position;
	auto newSize = mData.size;
	const auto bounds = text.getLocalBounds();
	float deltaX = newSize.x - (mmath::p2pX(20.f, newSize.x));

	//	buttons["right"] = new gui::Button(
	//				sf::Vector2f(boxShape.getPosition().x + boxShape.getSize().x, pos.y), 
	//				sf::Vector2f(mmath::p2pX(15.f, size.x), size.y), ">>");


	sf::FloatRect lBtn = {sf::Vector2f(newPos.x, newPos.y), sf::Vector2f(mmath::p2pX(15.f, newSize.x), newSize.y)};
	sf::FloatRect rBtn = {sf::Vector2f(newPos.x + deltaX, newPos.y), sf::Vector2f(mmath::p2pX(15.f, newSize.x), newSize.y)};

	boxShape.setPosition({newPos.x + (mmath::p2pX(10.f, newSize.x)), newPos.y});
	boxShape.setSize(sf::Vector2f(newSize.x - (mmath::p2pX(20.f, newSize.x)), newSize.y));
	text.setFont(*mData.font);
	text.setOrigin(bounds.position + bounds.size / 2.f);
	text.setPosition(newPos + newSize / 2.f);

	buttons["left"]->setRectangleBounds(lBtn);
	buttons["right"]->setRectangleBounds(rBtn);
}

Selector::Selector(sf::Vector2f pos, sf::Vector2f size, std::shared_ptr<sf::Font>& font,
				   unsigned int character_size, std::string list[],
				   unsigned nrOfElements, unsigned default_active_element)
	: text(*font, "", character_size) {

	mData.characterSize = character_size;
	mData.font = font;
	mData.isActive = true;
	mData.isVisable = true;
	mData.position = pos;
	mData.size = size;


	// init list
	for (size_t i = 0; i < nrOfElements; i++)
		this->list.push_back(list[i]);

	// init active element
	activeElement = default_active_element;
	text.setString(list[activeElement]);

	// init boxShape
	boxShape.setPosition({pos.x + (mmath::p2pX(10.f, size.x)), pos.y});
	boxShape.setSize(sf::Vector2f(size.x - (mmath::p2pX(20.f, size.x)), size.y));
	boxShape.setFillColor(sf::Color(50, 50, 50, 100));
	boxShape.setOutlineThickness(-1.f);
	boxShape.setOutlineColor(sf::Color(40, 40, 40, 120));

	// init buttons
	buttons["left"] = new gui::Button(sf::Vector2f(pos.x, pos.y), sf::Vector2f(mmath::p2pX(15.f, size.x), size.y), "<<");

	buttons["right"] = new gui::Button(sf::Vector2f(boxShape.getPosition().x + boxShape.getSize().x, pos.y), sf::Vector2f(mmath::p2pX(15.f, size.x), size.y), ">>");

	// init text
	text.setString(list[0]);
	text.setFillColor(sf::Color(255, 255, 255, 200));

	const auto bounds = text.getLocalBounds();
	// Переносимо origin у центр видимого тексту
	text.setOrigin(bounds.position + bounds.size / 2.f);

	text.setPosition(pos + size / 2.f);
	//+ size.y / 2.f - text.getGlobalBounds().size.y / 2.f
}

Selector::~Selector() {
	for (auto& it : buttons)
		delete it.second;
}

unsigned Selector::getActiveElementID() const { return activeElement; }

std::string Selector::getActiveElement() const {
	return list[activeElement];
}

void Selector::setActiveElement(unsigned int id) {
	activeElement = id;
	text.setString(list[id]);
}

void Selector::update(const float& delta_time, const sf::Vector2f& mousePosWindow) {
	updateKeyTime(delta_time);
	for (auto& it : buttons)
		it.second->update(delta_time, mousePosWindow);

	if (buttons["left"]->isPressed() && getKeytime()) {
		if (activeElement > 0)
			activeElement--;
		else
			activeElement = list.size() - 1;
		text.setString(list[activeElement]);
		updateTextPosition();
	} else if (buttons["right"]->isPressed() && getKeytime()) {
		if (activeElement >= list.size() - 1)
			activeElement = 0;
		else
			activeElement++;
		text.setString(list[activeElement]);
		updateTextPosition();
	}
}

void Selector::updateColor() {}

void Selector::updateTextPosition() {
	auto pos = boxShape.getPosition();
	auto size = boxShape.getSize();
	const auto bounds = text.getLocalBounds();
	// Переносимо origin у центр видимого тексту
	text.setOrigin(bounds.position + bounds.size / 2.f);
	text.setPosition(pos + size / 2.f);
}

void Selector::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(boxShape);

	for (auto& it : buttons)
		target.draw(*it.second);

	target.draw(text);
}
} // namespace gui