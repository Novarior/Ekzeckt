#include "checkbox.hpp"

void gui::CheckBox::insideUpdate() {
	auto newPos = mData.position;
	auto newSize = mData.size;
	const auto bounds = text.getLocalBounds();
	float offset = std::roundf(newSize.x * 0.15f);
	boxShape.setPosition(newPos);
	boxShape.setSize({newSize.x,newSize.x});

	text.setFont(*mData.font);
	text.setOrigin(bounds.position + bounds.size / 2.f);
	text.setPosition({newPos.x + newSize.x + offset, newPos.y + text.getGlobalBounds().size.y / 4.f});

	checkShape.setPosition({newPos.x + offset, newPos.y + offset});
	checkShape.setSize({newSize.x - offset * 2.f , newSize.x - offset * 2.f});
}

gui::CheckBox::CheckBox(sf::Vector2f _pos, float _size, std::string _text, bool _init, unsigned _charsize)
	: text(*FontManager::getFont(FontID::FONT_DEBUG_2), _text, _charsize), _mActive(_init) {
	mState = ComponentState::CS_IDLE;

	mData.position = _pos;
	mData.size.x = _size;
	mData.font = FontManager::getFont(FontID::FONT_DEBUG_2);
	mData.isActive = true;
	mData.isVisable = true;
	mData.characterSize = _charsize;



	// basic shape CHeckBox
	boxShape.setPosition(_pos);
	boxShape.setSize({_size,_size});
	boxShape.setFillColor(backfill);
	boxShape.setOutlineThickness(-1.f);
	boxShape.setOutlineColor(sf::Color::Black);

	// Внутрішній квадрат із позначкою
	float offset = std::roundf(_size * 0.15f);
	checkShape.setPosition({_pos.x + offset, _pos.y + offset});
	checkShape.setSize({_size - offset * 2.f , _size - offset * 2.f});
	checkShape.setFillColor(fill);

	// Текст поруч із прапорцем
	const auto bounds = text.getLocalBounds();
	text.setFillColor(sf::Color(220, 220, 220));
	text.setPosition({_pos.x + _size + offset, _pos.y + text.getGlobalBounds().size.y / 4.f});
}

gui::CheckBox::~CheckBox() {}

const bool gui::CheckBox::isCheckBoxActived() const { return _mActive; }
void gui::CheckBox::changeCheckBoxActivity(const bool _value) { _mActive = _value; }
void gui::CheckBox::togleCheckBoxActive() { _mActive = !_mActive; }

void gui::CheckBox::update(const float& delta_time, const sf::Vector2f& mousePos) {
	std::string txt = "CheckBox";
	mState = ComponentState::CS_IDLE;

	sf::Color offset(20, 20, 20, 0);
	if (boxShape.getGlobalBounds().contains(mousePos)) {
		mState = ComponentState::CS_HOVER;
		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
			mState = ComponentState::CS_ACTIVE;
	}

	switch (mState) {
	case ComponentState::CS_IDLE:
		checkShape.setFillColor(fill);
		boxShape.setFillColor(backfill);
		break;
	case ComponentState::CS_HOVER:
		checkShape.setFillColor(fill + offset);
		boxShape.setFillColor(backfill + offset);
		_isBlocked = false;
		break;
	case ComponentState::CS_ACTIVE:
		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && _isBlocked == false) {
			checkShape.setFillColor(fill - offset);
			boxShape.setFillColor(backfill - offset);
			togleCheckBoxActive();
			_isBlocked = true;
		}
		break;
	}
	_mActive == true ? text.setString(txt.append(": Enabled")) : text.setString(txt.append(": Disabled"));
}

void gui::CheckBox::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(boxShape, states);
	if (_mActive)
		target.draw(checkShape, states);
	target.draw(text, states);
}