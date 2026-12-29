#ifndef GUI_SIMPLE_CHECKBOX_HPP
#define GUI_SIMPLE_CHECKBOX_HPP

#include "../GUI_Component.hpp"

namespace gui {
class CheckBox: public GuiComponent {
private:
	bool _mActive = false;
	bool _isBlocked = false;

	sf::RectangleShape boxShape, checkShape;
	sf::Text text;

	sf::Color backfill = sf::Color(30, 40, 65);
	sf::Color fill = sf::Color(90, 120, 185);
protected:
	void insideUpdate();
public:
	CheckBox(sf::Vector2f _pos, float _size, std::string _text, bool _init = false, unsigned _charsize = 20U);
	~CheckBox();

	// Accessors
	
	// retunr true when element is active "check marker"
	const bool isCheckBoxActived() const; 

	// togle for "check marker" state to inverted Disable <--> Enable
	void togleCheckBoxActive(); 

	// set "check marker" to "Enable : true" or "Disable : false"
	void changeCheckBoxActivity(const bool _value);

	// Functions
	void update(const float& delta_time, const sf::Vector2f& mousePosWindow) override;

	void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
} // namespace gui
#endif // GUI_SIMPLE_CHECKBOX_HPP