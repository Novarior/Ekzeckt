#include "button.hpp"

void gui::Button::insideUpdate() {
	auto newPos = mData.position;
	auto newSize = mData.size;
	const auto bounds = mText.getLocalBounds();

	boxShape.setPosition(newPos);
	boxShape.setSize(newSize);
	mText.setFont(*mData.font);
	mText.setOrigin(bounds.position + bounds.size / 2.f);
	mText.setPosition(newPos + newSize / 2.f);
}

gui::Button::Button(sf::Vector2f position, sf::Vector2f size, std::string text, unsigned int id)
	:mText(*FontManager::getFont(FontID::FONT_GAMEF_02), text, 32U), mID(id) {
	mState = ComponentState::CS_IDLE;

	mData.position = position;
	mData.size = size;
	mData.font = FontManager::getFont(FontID::FONT_GAMEF_01);
	mData.characterSize = 32U;
	mData.isActive = true;
	mData.isVisable= true;


	boxShape.setPosition(sf::Vector2f(position.x, position.y));
	boxShape.setSize(sf::Vector2f(size.x, size.y));
	boxShape.setFillColor(mColors.shapeIdleColor);
	boxShape.setOutlineThickness(-1.f);
	boxShape.setOutlineColor(mColors.outlineIdleColor);

	mText.setFillColor(mColors.textIdleColor);
	
	const auto bounds = mText.getLocalBounds();
	// Переносимо origin у центр видимого тексту
	mText.setOrigin(bounds.position + bounds.size / 2.f);
	mText.setPosition(position + size / 2.f); 
}

void gui::Button::update(const float& delta_time, const sf::Vector2f& mousePosWindow) {
	if (!mData.isActive) {
		mState = ComponentState::CS_DISABLED;
		return;
	}

	mState = ComponentState::CS_IDLE;
	if (boxShape.getGlobalBounds().contains(mousePosWindow)) {
		mState = ComponentState::CS_HOVER;

		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
			mState = ComponentState::CS_ACTIVE;
	}

	updateColor();
}

void gui::Button::updateColor() {
	switch (mState) {
	case ComponentState::CS_IDLE:
		boxShape.setFillColor(mColors.shapeIdleColor);
		boxShape.setOutlineColor(mColors.outlineIdleColor);
		mText.setFillColor(mColors.textIdleColor);
		break;

	case ComponentState::CS_HOVER:
		boxShape.setFillColor(mColors.shapeHoverColor);
		boxShape.setOutlineColor(mColors.outlineHoverColor);
		mText.setFillColor(mColors.textHoverColor);
		break;

	case ComponentState::CS_ACTIVE:
		boxShape.setFillColor(mColors.shapeActiveColor);
		boxShape.setOutlineColor(mColors.outlineActiveColor);
		mText.setFillColor(mColors.textActiveColor);
		break;

	case ComponentState::CS_DISABLED:
		boxShape.setFillColor(mColors.shapeDisableColor);
		boxShape.setOutlineColor(mColors.outlineDisableColor);
		mText.setFillColor(mColors.textDisableColor);
		break;
	}
}

void gui::Button::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(boxShape, states);
	target.draw(mText, states);
}

const unsigned int gui::Button::getID() const { return mID; }
void gui::Button::setID(const unsigned int val) { mID = val; }
void gui::Button::setText(const std::string val) { mText.setString(val); }
const std::string gui::Button::getText() const { return mText.getString().toAnsiString(); }