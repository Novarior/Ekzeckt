#ifndef GUI_SIMPLE_SLIDER_HPP
#define GUI_SIMPLE_SLIDER_HPP

#include "../GUI_Component.hpp"
#include <memory>

namespace gui {
template <typename T>
class Slider:public GuiComponent {
protected:
	void insideUpdate() {
		auto newPos = mData.position;
		auto newSize = mData.size;
		float size2X = float(newSize.x) / 2.f;
		float size3Y = float(newSize.y) / 3.f;
		float size10Y = float(newSize.y) / 10.f;

		// init background shapes
		_leftCircleShape.setPosition(newPos);
		_leftCircleShape.setRadius(size3Y);

		_rightCircleShape.setPosition({newPos.x + newSize.x - size3Y * 2.f , newPos.y});
		_rightCircleShape.setRadius(size3Y);

		_sliderBox.setPosition({newPos.x + size3Y,newPos.y});
		_sliderBox.setSize({newSize.x - size3Y * 2,size3Y * 2.f});

		//int fill shapes
		float ratio = static_cast<float>(_value - _min) / _max;
		_sliderFillBox.setSize({newSize.x * ratio, (size3Y - size10Y) * 2.f});
		_sliderFillBox.setPosition({newPos.x + size3Y,newPos.y + size10Y});

		_sliderFillCircle.setRadius(size3Y - size10Y);
		_sliderFillCircle.setPosition({newPos.x + size10Y + newSize.x * ratio,newPos.y + size10Y});

		// text fields
		//const auto boundsName = _textValue.getLocalBounds();
		//_textValue.setOrigin(boundsName.position + boundsName.size / 2.f);
		//const auto boundsSlider = _nameSlider.getLocalBounds();
		//_nameSlider.setOrigin(boundsSlider.position + boundsSlider.size / 2.f);

		_textValue.setFont(*mData.font);
		_textValue.setPosition({newPos.x + newSize.x - size3Y / 2.f, newPos.y + newSize.y - size3Y});
		_nameSlider.setPosition({newPos.x + size3Y / 2.f, newPos.y + newSize.y - size3Y});

		_nameSlider.setFont(*mData.font);
		_textValue.setPosition({newPos.x + newSize.x - size3Y / 2.f, newPos.y + newSize.y - size3Y - mData.characterSize / 4.f});
		_nameSlider.setPosition({newPos.x + size3Y / 2.f, newPos.y + newSize.y - size3Y - mData.characterSize / 4.f});
	}

private:
	sf::RectangleShape _sliderBox, _sliderFillBox;
	sf::CircleShape _leftCircleShape, _rightCircleShape, _sliderFillCircle;

	sf::Text _nameSlider;
	sf::Text _textValue;
	T _value;
	T _newValue;
	T _min;
	T _max;

	bool isChanged = false;
	bool valueWasChanged = false;

	void draw(sf::RenderTarget& target, sf::RenderStates states) const override {
		// background
		target.draw(_leftCircleShape);
		target.draw(_rightCircleShape);
		target.draw(_sliderBox);
		// fill shape
		target.draw(_sliderFillBox);
		target.draw(_sliderFillCircle);
		// text
		target.draw(_textValue);
		target.draw(_nameSlider);
	}
public:
	Slider(sf::Vector2f position, sf::Vector2f size,
		   const std::shared_ptr<sf::Font>& font, const unsigned character_size = 20U,
		   T base_value = 0, T min_val = 0, T max_val = 0, const std::string& name = "FIX ME")
		: _value(base_value), _newValue(base_value), _min(min_val), _max(max_val),
		_nameSlider(*font, name, character_size), _textValue(*font, std::to_string(base_value), character_size) {
	
		mData.position = position;
		mData.size = size;
		mData.characterSize = character_size;
		mData.font = font;
		mData.isActive = true;
		mData.isVisable = true;


		float size2X = float(size.x) / 2.f;
		float size3Y = float(size.y) / 3.f;
		float size10Y = float(size.y) / 10.f;
		sf::Color backfill = sf::Color(30, 40, 65);
		sf::Color fill = sf::Color(90, 120, 185);

		// init background shapes
		_leftCircleShape.setPosition(position);
		_leftCircleShape.setRadius(size3Y);
		_leftCircleShape.setFillColor(backfill);

		_rightCircleShape.setPosition({position.x + size.x - size3Y * 2.f , position.y});
		_rightCircleShape.setRadius(size3Y);
		_rightCircleShape.setFillColor(backfill);

		_sliderBox.setPosition({position.x + size3Y,position.y});
		_sliderBox.setSize({size.x - size3Y * 2,size3Y * 2.f});
		_sliderBox.setFillColor(backfill);

		//int fill shapes
		float ratio = static_cast<float>(_value - _min) / _max;
		_sliderFillBox.setSize({size.x * ratio, (size3Y - size10Y) * 2.f});
		_sliderFillBox.setPosition({position.x + size3Y,position.y + size10Y});
		_sliderFillBox.setFillColor(fill);

		_sliderFillCircle.setRadius(size3Y - size10Y);
		_sliderFillCircle.setPosition({position.x + size10Y + size.x * ratio,position.y + size10Y});
		_sliderFillCircle.setFillColor(fill);
		_sliderFillCircle.setOutlineThickness(-1.f);
		_sliderFillCircle.setOutlineColor(sf::Color::Black);

		// text fields
		_textValue.setString(std::to_string((T)(base_value)));
		_textValue.setFillColor(sf::Color::White);
		_textValue.setLineAlignment(sf::Text::LineAlignment::Right);

		_textValue.setPosition({position.x + size.x - size3Y / 2.f, position.y + size.y - size3Y - character_size / 4.f});
		_nameSlider.setPosition({position.x + size3Y / 2.f, position.y + size.y - size3Y - character_size / 4.f});
	}

	// destructor
	~Slider() {}

	const T getValue() {
		return _value;
		valueWasChanged = false;
	}
	void setCurrentValue(T _val) {
		if (_min < _val < _max) {
			_value = _val;
			valueWasChanged = true;
		}
	}
	const bool isValueChanged() const { return valueWasChanged; }

	// update slider (cricles) position and value using mouse position
	// if mouse is on slider, slider is litle bit bigger and litle bit red

	void update(const float& dt, const sf::Vector2f& mousePosView) {
		mState = ComponentState::CS_IDLE;
		if (_sliderBox.getGlobalBounds().contains(mousePosView) && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
			mState = ComponentState::CS_HOVER;

			float radius = _sliderFillCircle.getRadius();
			float minX = _sliderBox.getPosition().x - radius;
			float maxX = minX + _sliderBox.getSize().x;

			float new_x = mousePosView.x - radius;
			new_x = std::fmax(new_x, minX);
			new_x = std::fmin(new_x, maxX);


			float centerX = new_x;
			_sliderFillCircle.setPosition({centerX , _sliderFillCircle.getPosition().y});

			float ratio = (centerX - minX) / _sliderBox.getSize().x;
			ratio = std::fmax(0.f, std::fmin(1.f, ratio));
			ratio = std::round(ratio * 100.0f) / 100.0f;


			_value = static_cast<T>(_min) + ratio * (static_cast<T>(_max) - static_cast<T>(_min));
			_value = std::round(_value * 1000.0f) / 1000.0f;

			if (_value != _newValue) {
				isChanged = true;
				_newValue = _value;
			} else {
				isChanged = false;
			}

			_sliderFillBox.setSize({ratio * _sliderBox.getSize().x, _sliderFillBox.getSize().y});
			_textValue.setString(std::to_string((T)(_value)));
			valueWasChanged = true;
		}
	}

	bool isChangedValue() const { return isChanged; }


}; // namespace gui
typedef Slider<int> SliderInt;
typedef Slider<unsigned int> SliderUInt;
typedef Slider<float> SliderFloat;
};
#endif // !GUI_SIMPLE_SLIDER_HPP