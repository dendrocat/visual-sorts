#include <visual/Statistics.hpp>

#include "font.h"

Statistics::Statistics(const VectorModel& model) : _model(model), _text(_font) {

	if (!_font.openFromMemory(visual::jetbrains_mono_data,
							  visual::jetbrains_mono_data_len))
		throw FontNotFoundException{ "Error occured with open font" };
	_text.setFillColor(sf::Color::White);
	lines.resize(5);
	lines[1] = "Array size: " + std::to_string(_model.size());
}

void Statistics::setSort(const std::string sort) { lines[0] = std::move(sort); }
void Statistics::setSize(const unsigned int size) { _text.setCharacterSize(size); }
void Statistics::setPosition(const sf::Vector2f pos) { _text.setPosition(pos); }

void Statistics::update() {
	lines[2] = "Compares: " + std::to_string(_model.compares());
	lines[3] = "Sets: " + std::to_string(_model.sets());
	lines[4] = "Swaps: " + std::to_string(_model.swaps());

	std::string txt;
	for (const auto& line : lines) txt += line + "\n";
	_text.setString(txt);
}

void Statistics::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(_text, states);
}
