#ifndef GUI_SIMPLE_SELECTOR_HPP
#define GUI_SIMPLE_SELECTOR_HPP

#include "button.hpp"
#include <map>
namespace gui {
class Selector:public GuiComponent {
private:
	std::map<std::string, gui::Button*> buttons;
	std::vector<std::string> list;
	sf::Text text;
	unsigned int activeElement;
	sf::RectangleShape boxShape;

	void updateTextPosition();
protected:
	void insideUpdate();

public:
	Selector(sf::Vector2f pos, sf::Vector2f size, std::shared_ptr<sf::Font>& font,
			 unsigned int character_size, std::string list[],
			 unsigned nrOfElements, unsigned default_active_element = 0);
	virtual ~Selector();

	// accessors
	unsigned getActiveElementID() const;
	std::string getActiveElement() const;
	void setActiveElement(unsigned int id);

	void updateColor();
	void update(const float& delta_time, const sf::Vector2f& mousePosWindow);

	void draw(sf::RenderTarget& target, sf::RenderStates states) const;
};
} // namespace gui
#endif // GUI_SELECTOR_HPP