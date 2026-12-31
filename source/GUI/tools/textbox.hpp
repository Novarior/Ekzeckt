#ifndef GUI_TEXTBOX_COMPONENT_HPP
#define GUI_TEXTBOX_COMPONENT_HPP

#include "../GUI_Component.hpp"

constexpr char32_t BACKSPACE = U'\b'; // 8
constexpr char32_t TAB = U'\t'; // 9
constexpr char32_t LINE_FEED = U'\n'; // 10
constexpr char32_t CARRIAGE_RETURN = U'\r'; // 13
constexpr char32_t ESCAPE = 27;
constexpr char32_t DELETE_CHAR = 127;

namespace gui {
class TextBox: public GuiComponent {
private:
	bool selected;

	sf::RectangleShape boxShape;
	sf::Text mText;
	sf::Text placeholderText;
	sf::RectangleShape cursor;

	sf::Clock cursorBlinkTimer;
	bool showCursor;

	sf::Color placeholderColor;

	unsigned characterslimit;
	bool bMultiline;

protected:
	void insideUpdate();

public:
	/**
	 * @brief Construct a new Text Box object
	 *
	 * @param position - position of textbox
	 * @param size - size of textbox
	 * @param font - font of text
	 * @param placeholder - placeholder text when empty
	 * @param character_size - text size
	 * @param character_limit - max character limit (0 for unlimited)
	 * @param multiline - allows multiline input
	 */
	TextBox(sf::Vector2f position, sf::Vector2f size, std::shared_ptr <sf::Font >font, std::string placeholder = "",
			unsigned character_size = 24, unsigned character_limit = 0, bool multiline = false);

	~TextBox();

	// Accessors
	const std::string getText() const;
	const bool isSelected() const;

	// Modifiers
	void setLimit(unsigned limit);
	void setMultiline(bool multiline);
	void setSelected(bool selected);
	void setText(const std::string text);
	void setPlaceholder(const std::string placeholder);

	void inputLogic(char32_t charTyped);
	void deleteLastChar();
	void updateCursorPosition();

	// Functions
	void update(const float& delta_time, const sf::Vector2f& mousePosWindow);
	void handleInput(const sf::Event& event);
	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

} // namespace gui
#endif /* TEXTBOX */