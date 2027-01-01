#include "textbox.hpp"

void gui::TextBox::applyTextAlignement() {
	// The enum forms a 3 x 3 grid: column = value % 3, row = value / 3.
	const int value = static_cast<int>(textAligned);
	const int column = value % 3;
	const int row = value / 3;
	const float x = column / 2.f;
	const float y = row / 2.f;
	constexpr float padding = 5.f;

	const auto lineAlignment = column == 0 ? sf::Text::LineAlignment::Left :
		column == 1 ? sf::Text::LineAlignment::Center : sf::Text::LineAlignment::Right;

	auto align = [&](sf::Text& text) {
		text.setLineAlignment(lineAlignment);
		const auto bounds = text.getLocalBounds();

		// Keep the line height stable while typing.
		float height = static_cast<float>(text.getCharacterSize());
		for (const auto ch : text.getString())
			if (ch == U'\n')
				height += text.getFont().getLineSpacing(text.getCharacterSize()) * text.getLineSpacing();

		text.setPosition({
			mData.position.x + padding + (mData.size.x - 2.f * padding - bounds.size.x) * x - bounds.position.x,
			mData.position.y + padding + (mData.size.y - 2.f * padding - height) * y
		});
	};

	align(mText);
	align(placeHolderText);
	updateCursorPosition();
}

void gui::TextBox::insideUpdate() {
	boxShape.setPosition(mData.position);
	boxShape.setSize(mData.size);
	mText.setFont(*mData.font);
	placeHolderText.setFont(*mData.font);
	applyTextAlignement();
}


gui::TextBox::TextBox(sf::Vector2f position, sf::Vector2f size, std::shared_ptr<sf::Font> font,
					  std::string placeholder, unsigned character_size, unsigned character_limit,
					  TextAlignementInBox text_alignement)
	: mText(*font, "", character_size), placeHolderText(*font, placeholder, character_size),
	characterslimit(character_limit), textAligned(text_alignement) {

	mData.position = position;
	mData.size = size;
	mData.characterSize = character_size;
	mData.isActive = true;
	mData.isVisable = true;
	mData.font = font;

	mState = ComponentState::CS_IDLE;
	selected = false;
	showCursor = false;

	// Налаштування основного поля введення
	boxShape.setPosition(position);
	boxShape.setSize(size);
	boxShape.setFillColor(sf::Color(50, 50, 50, 200));
	boxShape.setOutlineThickness(1.f);
	boxShape.setOutlineColor(sf::Color(150, 150, 150, 200));

	// Налаштування тексту
	mText.setFillColor(sf::Color(255, 255, 255, 255));
	mText.setPosition({position.x + 5.f, position.y + 5.f});

	// Налаштування тексту-підказки
	placeHolderText.setFillColor(sf::Color(180, 180, 180, 200));
	placeHolderText.setPosition({position.x + 5.f, position.y + 5.f});

	// Налаштування курсора
	cursor.setSize({2.f, static_cast<float>(character_size)});
	cursor.setFillColor(sf::Color(255, 255, 255, 200));
	cursor.setPosition({position.x + 5.f, position.y + 5.f});

	// Налаштування кольорів для різних станів
	mColors.textIdleColor = sf::Color(255, 255, 255, 200);
	mColors.textHoverColor = sf::Color(255, 255, 255, 255);
	mColors.textActiveColor = sf::Color(255, 255, 255, 255);

	mColors.shapeIdleColor = sf::Color(50, 50, 50, 200);
	mColors.shapeHoverColor = sf::Color(60, 60, 60, 200);
	mColors.shapeActiveColor = sf::Color(70, 70, 70, 200);

	mColors.outlineIdleColor = sf::Color(150, 150, 150, 200);
	mColors.outlineHoverColor = sf::Color(200, 200, 200, 255);
	mColors.outlineActiveColor = sf::Color(255, 255, 255, 255);

	placeholderColor = sf::Color(180, 180, 180, 200);
	applyTextAlignement();
}

gui::TextBox::~TextBox() {
	// Деструктор
}

// Методи доступу
const std::string gui::TextBox::getText() const {
	return  mText.getString().toAnsiString();
}

const bool gui::TextBox::isSelected() const { return  selected; }

// Методи зміни
void gui::TextBox::setLimit(unsigned characterslimit) { characterslimit = characterslimit; }

void gui::TextBox::setMultiline(bool multiline) { multiline = multiline; }

void gui::TextBox::setSelected(bool _selected) {
	selected = _selected;
	// Коли вибираємо текстове поле, скидаємо таймер курсора
	if (selected)
		cursorBlinkTimer.restart();
}

void gui::TextBox::setText(const std::string text) {
	mText.setString(text);
	applyTextAlignement();
}

void gui::TextBox::setPlaceholder(const std::string placeholder) {
	placeHolderText.setString(placeholder);
	applyTextAlignement();
}

// Функції
void gui::TextBox::update(const float& delta_time, const sf::Vector2f& mousePosWindow) {
	// Скидання стану
	//mState = ComponentState::CS_IDLE;

	//// Перевірка наведення вказівника миші
	//if (boxShape.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePosWindow))) {
	//	mState = ComponentState::CS_HOVER;

	//	// Якщо натиснули ліву кнопку миші, вибираємо поле
	//	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
	//		mState = ComponentState::CS_ACTIVE;
	//		selected = true;
	//		cursorBlinkTimer.restart();
	//	}
	//}
	//// Якщо натиснули ліву кнопку миші поза полем, знімаємо виділення
	//else if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
	//	selected = false;

	// Оновлення вигляду поля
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

	default:
		boxShape.setFillColor(sf::Color::Red);
		boxShape.setOutlineColor(sf::Color::Green);
		mText.setFillColor(sf::Color::Blue);
		break;
	}

	// Блимання курсора кожні 0,5 секунди
	if (selected)
		if (cursorBlinkTimer.getElapsedTime().asSeconds() >= 0.5f) {
			showCursor = !showCursor;
			cursorBlinkTimer.restart();
		}
}

bool gui::TextBox::handleInput(const sf::Event& event) {
	if (const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>();
		mouse && mouse->button == sf::Mouse::Button::Left) {
		setSelected(boxShape.getGlobalBounds().contains(
			sf::Vector2f(mouse->position)));

		if (selected)
			mState = ComponentState::CS_ACTIVE;
	}

	if (selected) {
		if (const auto* text = event.getIf<sf::Event::TextEntered>())
			inputLogic(text->unicode);
	} else
		mState = ComponentState::CS_IDLE;

	return selected;
}

void gui::TextBox::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(boxShape, states);
	target.draw(mText, states);

	if (selected && showCursor)
		target.draw(cursor, states);

	if (mText.getString().getSize() == 0 && !selected)
		target.draw(placeHolderText, states);
}

void gui::TextBox::inputLogic(char32_t charTyped) {
	// Якщо натиснуто Backspace і рядок не порожній, видаляємо останній символ
	if (charTyped == BACKSPACE && mText.getString().getSize() > 0)
		deleteLastChar();
	// Якщо натиснуто DELETE_CHAR і рядок не порожній, видаляємо весь рядок
	if (charTyped == DELETE_CHAR && mText.getString().getSize() > 0) {
		mText.setString("");
		applyTextAlignement();
	}
	// яЯкщо натиснуто Enter то знімаємо фокус з текстбоксу
	if (charTyped == CARRIAGE_RETURN || charTyped == LINE_FEED) {
		selected = false;
		return;
	}
	// Якщо ліміт не перевищено й введено друкований символ
	else if (charTyped != BACKSPACE &&
			 (characterslimit == 0 || mText.getString().getSize() < characterslimit)) {

		if (charTyped < 32 || charTyped != DELETE_CHAR) // Інакше додаємо введений символ
			mText.setString(mText.getString() + static_cast<char32_t>(charTyped));
		applyTextAlignement();
	}
}

void gui::TextBox::deleteLastChar() {
	sf::String strr;

	std::wstring str = mText.getString().toWideString();
	if (!str.empty()) {
		str.pop_back();
		mText.setString(str);
		applyTextAlignement();
	}
}

void gui::TextBox::updateCursorPosition() {
	const auto& glyphs = mText.getShapedGlyphs();
	auto pos = mText.getPosition();

	if (!glyphs.empty()) {
		const auto& last = glyphs.back();
		pos.x += last.position.x + last.glyph.advance;
		pos.y += last.baseline - static_cast<float>(mText.getCharacterSize());
	}

	cursor.setPosition(pos);
}
