#ifndef GUI_SIMPLE_STATIC_SELECTOR_HPP
#define GUI_SIMPLE_STATIC_SELECTOR_HPP

#include "button.hpp"
#include <map>
namespace gui {
class StaticSelector:public GuiComponent {
private:
	std::map<std::string, gui::Button*> buttons;
	float valueMax;
	float value;
	float sizeStep;
	sf::Text text;
	std::string additionaText;
	bool addritionalText_flag;
	unsigned int activeElement;
	sf::RectangleShape boxShape;

	bool ValueIsChanged;

	void updateTextPosition();
protected:
	void insideUpdate();
public:
	StaticSelector(sf::Vector2f position, sf::Vector2f size,
				   unsigned int character_size, float current_value = 0.f, float max_value = 10.f,
				   float change_step = 1.f, bool addritional_text = false, std::string add_text = "");
	virtual ~StaticSelector();

	const bool isValueChanged() const;
	void closeChangeValue();
	// accessors
	const float getCurrentValue() const;
	void setCurrentValue(const float value);
	void setSizeStep(const float size_step);

	void update(const float& delta_time, const sf::Vector2f& mousePos);

	// render
	void draw(sf::RenderTarget& target, sf::RenderStates states) const;
};
}; // namespace gui
#endif // GUI_STATIC_SELECTOR_HPP