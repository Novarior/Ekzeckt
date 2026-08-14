#include "LSystem.hpp"
#include <cstddef>

bool LSystem::compareByGreen(const sf::RectangleShape& a, const sf::RectangleShape& b) {
	sf::Color colorA = a.getFillColor();
	sf::Color colorB = b.getFillColor();
	return colorA.g < colorB.g;
}

size_t LSystem::getAxiomSize() { return sentence.length(); }

LSystem::LSystem() {
	line.resize(1, sf::RectangleShape(sf::Vector2f(1, 1)));
}

LSystem::~LSystem() {
	while (!stack.empty())
		stack.pop();
	line.clear();
	rules.clear();
	sentence.clear();
}

void LSystem::generate() {
	if (!line.empty())
		line.clear();
	line.resize(1, sf::RectangleShape(sf::Vector2f(1, 1)));

	data.isGeneratorEnable = false;
	data.pos = sf::Vector2f(0, 0);
	data.angle = 15;
	data.currentAngle = 0;
	data.width = 15;
	data.length = 25;
	data.half_length = -data.width / 2;
	data.steps = 9;
	data.alpha = 255;
	data.chanceSkip = 50;
	data.seed = 0;
	axiom = "qqqs";
	sentence = axiom;

	generateSentence();

	applyRules();
}

void LSystem::generateSentence() {
	for (int i = 0; i < data.steps; ++i) {
		std::string nextSentence;

		for (char c : sentence)
			if (rules.find(c) != rules.end())
				nextSentence += rules[c];
			else
				nextSentence += c;

		sentence = nextSentence;
	}
}

sf::Vector2f LSystem::rotate(sf::Vector2f v, float angle) {
	float rad = angle * M_PI / 180;
	float x = v.x * cos(rad) - v.y * sin(rad);
	float y = v.x * sin(rad) + v.y * cos(rad);
	return sf::Vector2f(x, y);
}

void LSystem::applyRules() {
	data.isGeneratorEnable = true;
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dis(0, 100);
	std::uniform_int_distribution<> dis_angle(0, 25);
	std::uniform_int_distribution<> dis_color(80, 220);

	sf::RectangleShape bufferShape;
	debug_dots = sf::VertexArray(sf::PrimitiveType::Points, sentence.size());
	sf::Vertex p;
	data.nextPos = {0, 0};
	int randcolor = dis_color(gen);

	for (char current : sentence) {

		int chance = dis(gen);
		switch (current) {
		case 'd':
		{
			if (chance < data.chanceSkip)
				break;
			bufferShape.setSize(sf::Vector2f(data.width, data.length));
			bufferShape.setOrigin(sf::Vector2f(data.width / 2, data.length));
			bufferShape.setPosition(data.nextPos + data.offsetPos);
			bufferShape.setRotation(sf::degrees(data.currentAngle));
			bufferShape.setFillColor(sf::Color(80, 35, 25, data.alpha));

			////DEBUG

			p.position = sf::Vector2f(data.nextPos + data.offsetPos);
			p.color = sf::Color::White;

			debug_dots.append(p);

			data.nextPos = data.pos + rotate(sf::Vector2f(0, -data.length), data.currentAngle + dis_angle(gen) * 0.3);
			data.pos = data.nextPos;

			line.push_back(bufferShape);
			break;
		}
		case 'q':
		{
			if (chance < data.chanceSkip)
				break;

			bufferShape.setSize(sf::Vector2f(data.width, data.length));
			bufferShape.setOrigin(sf::Vector2f(data.width / 2, data.length));
			bufferShape.setPosition(data.nextPos + data.offsetPos);
			bufferShape.setRotation(sf::degrees(data.currentAngle + dis_angle(gen) * 0.15));
			bufferShape.setFillColor(sf::Color(80, 35, 25, data.alpha));

			////DEBUG
			p.position = sf::Vector2f(data.nextPos + data.offsetPos);
			p.color = sf::Color::White;
			debug_dots.append(p);

			data.pos = data.nextPos;
			line.push_back(bufferShape);
			break;
		}
		case 's':
		{
			bufferShape.setSize(sf::Vector2f(data.length + dis_angle(gen) % 3 + 1, data.width * 2.25));
			bufferShape.setOrigin(sf::Vector2f(data.width / 2, data.length));
			bufferShape.setPosition(data.pos + data.offsetPos);
			bufferShape.setRotation(sf::degrees(data.currentAngle + dis_angle(gen)));

			randcolor = dis_color(gen);
			bufferShape.setFillColor(sf::Color(0, randcolor, 0));
			line.push_back(bufferShape);
			data.nextPos = data.pos + rotate(sf::Vector2f(0, -data.width), data.currentAngle + dis_angle(gen) * 0.5);
			data.pos = data.nextPos;
			break;
		}
		case '|':
		{
			bufferShape.setSize(sf::Vector2f(data.length + dis_angle(gen) % 3 + 1, data.width * 2.25));
			bufferShape.setOrigin(sf::Vector2f(data.width / 2, data.length));
			bufferShape.setPosition(data.pos + data.offsetPos);

			bufferShape.setRotation(
				sf::degrees(data.currentAngle +
				dis_angle(gen)));

			randcolor = dis_color(gen);
			bufferShape.setFillColor(sf::Color(0, randcolor, 0));

			line.push_back(bufferShape);
			data.nextPos = data.pos + rotate(sf::Vector2f(0, -data.width), data.currentAngle + dis_angle(gen) * 0.5);
			data.pos = data.nextPos;
			break;
		}
		case '+':
			data.currentAngle += 25.f + dis_angle(gen);
			break;
		case '-':
			data.currentAngle -= 25.f + dis_angle(gen);
			break;
		case '[':
			if (data.length > 2.f)
				data.length *= 0.85f;
			if (data.width > 1.f)
				data.width *= 0.75f;
			data.alpha *= uint8_t(float(data.alpha) * 0.9f);
			// data.half_length = - data.width / 2;
			stack.push(data);
			break;
		case ']':
			data = stack.top();
			stack.pop();
			break;
		default:
			break;
		};
	}

	std::sort(line.begin(), line.end(), compareByGreen);
	data.isGeneratorEnable = false;
}

void LSystem::update(const float& delta_time) {
	// line[1].rotate(sf::radians(delta_time));
}

void LSystem::render(sf::RenderTarget& target) { // render shapes
	if (!data.isGeneratorEnable)
		for (auto& shape : line)
			target.draw(shape);

	// target.draw(debug_dots);
}