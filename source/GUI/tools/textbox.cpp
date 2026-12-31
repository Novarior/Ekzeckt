#include "textbox.hpp"

void gui::TextBox::insideUpdate() {
	auto newPos = mData.position;
	auto newSize = mData.size;
	const auto bounds = mText.getLocalBounds();

	mText.setFont(*mData.font);
	placeholderText.setFont(*mData.font);

	mText.setPosition({newPos.x + 5.f, newPos.y + 5.f});
	placeholderText.setPosition({newPos.x + 5.f, newPos.y + 5.f});
	cursor.setPosition({newPos.x + 5.f, newPos.y + 5.f});
}

gui::TextBox::TextBox(sf::Vector2f position, sf::Vector2f size,
					  std::shared_ptr <sf::Font >font,
					  std::string placeholder, unsigned character_size, unsigned character_limit, bool multiline)
	: mText(*font, "", character_size), placeholderText(*font, placeholder, character_size) {
	mData.position = position;
	mData.size = size;
	mData.characterSize = character_size;
	mData.isActive = true;
	mData.isVisable = true;
	mData.font = font;

	mState = ComponentState::CS_IDLE;
	selected = false;
	showCursor = false;
	characterslimit = 30;
	bMultiline = multiline;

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
	placeholderText.setFillColor(sf::Color(180, 180, 180, 200));
	placeholderText.setPosition({position.x + 5.f, position.y + 5.f});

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

void gui::TextBox::setSelected(bool selected) {
	selected = selected;
	// Коли вибираємо текстове поле, скидаємо таймер курсора
	if (selected)
		cursorBlinkTimer.restart();
}

void gui::TextBox::setText(const std::string text) {
	mText.setString(text);
	updateCursorPosition();
}

void gui::TextBox::setPlaceholder(const std::string placeholder) {
	placeholderText.setString(placeholder);
}

// Функції
void gui::TextBox::update(const float& delta_time, const sf::Vector2f& mousePosWindow) {
	// Скидання стану
	mState = ComponentState::CS_IDLE;

	// Перевірка наведення вказівника миші
	if (boxShape.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePosWindow))) {
		mState = ComponentState::CS_HOVER;

		// Якщо натиснули ліву кнопку миші, вибираємо поле
		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
			mState = ComponentState::CS_ACTIVE;
			selected = true;
			cursorBlinkTimer.restart();
		}
	}
	// Якщо натиснули ліву кнопку миші поза полем, знімаємо виділення
	else if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
		selected = false;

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

void gui::TextBox::handleInput(const sf::Event& event) {
	if (selected)
		if (auto textEvent = event.getIf<sf::Event::TextEntered>())
			inputLogic(textEvent->unicode);
}

void gui::TextBox::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(boxShape, states);
	target.draw(mText, states);

	if (selected && showCursor)
		target.draw(cursor, states);

	if (mText.getString().getSize() == 0 && !selected)
		target.draw(placeholderText, states);
}

void gui::TextBox::inputLogic(char32_t charTyped) {
	// Якщо натиснуто Backspace і рядок не порожній, видаляємо останній символ
	if (charTyped == BACKSPACE && mText.getString().getSize() > 0)
		deleteLastChar();
	// Якщо натиснуто DELETE_CHAR і рядок не порожній, видаляємо весь рядок
	if (charTyped == DELETE_CHAR && mText.getString().getSize() > 0) 		{
		mText.setString("");
		updateCursorPosition();
	}
	// Якщо ліміт не перевищено й введено друкований символ
	else if (charTyped != BACKSPACE &&
			 (characterslimit == 0 || mText.getString().getSize() < characterslimit)) {
 		if (bMultiline && (charTyped == CARRIAGE_RETURN || charTyped == LINE_FEED) )
			mText.setString(mText.getString() + "\n");
		else if (charTyped < 32 || charTyped != DELETE_CHAR) // Інакше додаємо введений символ
			mText.setString(mText.getString() + static_cast<char32_t>(charTyped));
		updateCursorPosition();
	}
}

void gui::TextBox::deleteLastChar() {
	sf::String strr;

	std::wstring str = mText.getString().toWideString();
	if (!str.empty()) {
		str.pop_back();
		mText.setString(str);
		updateCursorPosition();
	}
}

void gui::TextBox::updateCursorPosition() {
	sf::Vector2f boxoffset = {boxShape.getPosition().x + 5.f,  boxShape.getPosition().y + 5.f};
	if (mText.getString().isEmpty())
		cursor.setPosition(boxoffset);
	else {	// Переміщуємо курсор у кінець тексту

		const auto& glyphs = mText.getShapedGlyphs();
		auto pos = mText.getPosition();

		if (!glyphs.empty()) {
			const auto& last = glyphs.back();
			pos.x += last.position.x + last.glyph.advance;
			pos.y += last.position.y;
		}

		cursor.setPosition(pos);
	}
}