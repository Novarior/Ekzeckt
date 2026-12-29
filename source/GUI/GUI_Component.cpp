#include "GUI_Component.hpp"

gui::GuiComponent::GuiComponent():
	mData(sf::Vector2f(0.f, 0.f), sf::Vector2f(0.f, 0.f), FontManager::getFont(FontID::FONT_GAMEF_02), 18U, true, true),
	mState(ComponentState::CS_IDLE), mColors() {}

gui::GuiComponent::~GuiComponent() {}

void gui::GuiComponent::togleActive() {
	mData.isActive = !mData.isActive;
	if (mData.isActive)
		mState = ComponentState::CS_IDLE;
	else
		mState = ComponentState::CS_DISABLED;
}

void gui::GuiComponent::changeActivity(const bool _value) {
	mData.isActive = _value;
	if (_value)
		mState = ComponentState::CS_IDLE;
	else
		mState = ComponentState::CS_DISABLED;
}
void gui::GuiComponent::setPosition(const sf::Vector2f _pos) {
	mData.position = _pos;
	insideUpdate();
}

void gui::GuiComponent::setSize(const sf::Vector2f _size) {
	mData.size = _size;
	insideUpdate();
}

void gui::GuiComponent::setRectangleBounds(const sf::FloatRect _rect) {
	mData.position = _rect.position;
	mData.size = _rect.size;
	insideUpdate();
}

void gui::GuiComponent::updateKeyTime(const float& delta_time) {
	if (mTimer.clock < mTimer.maxTime) mTimer.clock += delta_time;
}

const bool gui::GuiComponent::getKeytime() {
	if (mTimer.clock >= mTimer.maxTime) {
		mTimer.clock = 0.f;
		return true;
	}
	return false;
}

void gui::GuiComponent::updateColor() {}
const sf::Vector2f gui::GuiComponent::getPosition() const { return mData.position; }
const sf::Vector2f gui::GuiComponent::getSize() const { return mData.size; }
const sf::FloatRect gui::GuiComponent::getBounds() const { return sf::FloatRect(mData.position, mData.size); }
const bool gui::GuiComponent::isDisabled() const { return !mData.isActive; }
const bool gui::GuiComponent::isActived() const { return mData.isActive; }
const bool gui::GuiComponent::isPressed() const { return (mState == ComponentState::CS_ACTIVE && mData.isActive) ? true : false; }
const bool gui::GuiComponent::isHover() const { return (mState == ComponentState::CS_HOVER && mData.isActive) ? true : false; }

const bool gui::GuiComponent::isVisable() const { return mData.isVisable; }
void gui::GuiComponent::togleVisability() { mData.isVisable = !mData.isVisable; }