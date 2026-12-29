#include "staticSelector.hpp"
#include "../../core/math/mathUtils.hpp"

namespace gui {
// private functions

void StaticSelector::updateTextPosition() {

	auto newPos = mData.position;
	auto newSize = mData.size;
	const auto bounds = text.getLocalBounds();

	sf::FloatRect lBtn = {sf::Vector2f(newPos.x, newPos.y), sf::Vector2f(mmath::p2pX(15.f, newSize.x), newSize.y)};
	sf::FloatRect rBtn = {sf::Vector2f(boxShape.getPosition().x + boxShape.getSize().x, newPos.y), 
		sf::Vector2f(mmath::p2pX(15.f, newSize.x), newSize.y)};

	boxShape.setPosition({newPos.x + (mmath::p2pX(10.f, newSize.x)), newSize.y});
	boxShape.setSize(sf::Vector2f(newSize.x - (mmath::p2pX(20.f, newSize.x)), newSize.y));

	text.setOrigin(bounds.position + bounds.size / 2.f);
	text.setPosition(newPos + newSize / 2.f);

	buttons["left"]->setRectangleBounds(lBtn);
	buttons["right"]->setRectangleBounds(rBtn);

}

void StaticSelector::insideUpdate() {}

StaticSelector::StaticSelector(sf::Vector2f position, sf::Vector2f size, 
							   unsigned int character_size, float current_value, 
							   float max_value, float change_step, bool addritional_text, 
							   std::string add_text)
	: valueMax(max_value), value(current_value), sizeStep(change_step),
	text(*FontManager::getFont(FontID::FONT_GAMEF_01), "", character_size) {

	mData.position = position;
	mData.size = size;
	mData.font = FontManager::getFont(FontID::FONT_GAMEF_01);
	mData.characterSize = character_size;
	mData.isActive = true;
	mData.isVisable = true;

	// init boxShape
	this->boxShape.setPosition({position.x + (mmath::p2pX(10.f, size.x)), position.y});
	this->boxShape.setSize(sf::Vector2f(size.x - (mmath::p2pX(20.f, size.x)), size.y));
	this->boxShape.setFillColor(sf::Color(50, 50, 50, 100));
	this->boxShape.setOutlineThickness(-1.f);
	this->boxShape.setOutlineColor(sf::Color(40, 40, 40, 120));
	// init text
	this->text.setFillColor(sf::Color(255, 255, 255, 200));
	this->text.setPosition(
		{this->boxShape.getPosition().x + this->boxShape.getSize().x / 2.f - this->text.getGlobalBounds().size.x / 2.f,
		 this->boxShape.getPosition().y + this->boxShape.getSize().y / 2.f - this->text.getGlobalBounds().size.y / 2.f});
	// init value's

	// init buttons
	this->buttons["left"] = new gui::Button(sf::Vector2f(position.x, position.y),
											sf::Vector2f(mmath::p2pX(10.f, size.x), size.y), "-");

	this->buttons["right"] = new gui::Button(sf::Vector2f(this->boxShape.getPosition().x + this->boxShape.getSize().x, position.y),
											 sf::Vector2f(mmath::p2pX(10.f, size.x), size.y), "+");

	this->addritionalText_flag = addritional_text;
	if (this->addritionalText_flag)
		this->additionaText = add_text;
}

StaticSelector::~StaticSelector() {
	for (auto& it : this->buttons)
		delete it.second;
}

// accessors
const float StaticSelector::getCurrentValue() const { return this->value; }
void StaticSelector::setCurrentValue(const float value) { this->value = value; }
void StaticSelector::setSizeStep(const float size_step) { this->sizeStep = size_step; }

const bool StaticSelector::isValueChanged() const { return this->ValueIsChanged; }

void StaticSelector::closeChangeValue() { this->ValueIsChanged = false; }

void StaticSelector::update(const float& delta_time, const sf::Vector2f& mousePos) {
	this->updateKeyTime(delta_time);
	for (auto& it : this->buttons)
		it.second->update(delta_time, mousePos);

	if (this->buttons["left"]->isPressed() && this->getKeytime()) {
		if (this->value > -this->valueMax)
			this->value -= this->sizeStep;
		else
			this->value = this->valueMax;
		this->ValueIsChanged = true;
	}
	if (this->buttons["right"]->isPressed() && this->getKeytime()) {
		if (this->value < this->valueMax)
			this->value += this->sizeStep;
		else
			this->value = -this->valueMax;
		this->ValueIsChanged = true;
	}
	std::stringstream ss;
	if (this->addritionalText_flag && this->additionaText != "")
		ss << this->additionaText;
	ss << std::fixed << std::setprecision(1) << this->value;

	this->text.setString(ss.str());
	this->text.setPosition(
		{this->boxShape.getPosition().x + this->boxShape.getSize().x / 2.f - this->text.getGlobalBounds().size.x / 2.f,
		 this->boxShape.getPosition().y + this->boxShape.getSize().y / 2.f - this->text.getGlobalBounds().size.y / 2.f});
}

// render
void StaticSelector::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(this->boxShape);
	for (auto& it : this->buttons)
		target.draw(*it.second);

	target.draw(this->text);
}
};