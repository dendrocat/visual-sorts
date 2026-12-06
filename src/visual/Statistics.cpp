#include <visual/Statistics.hpp>

#include "font.h"

Statistics::Statistics(std::size_t count) : _count(count), _text(_font) {
	if (!_font.openFromMemory(visual::jetbrains_mono_data,
							  visual::jetbrains_mono_data_len))
		throw FontNotFoundException{ "Error occured with open font" };
	_text.setFillColor(sf::Color::White);
	lines.resize(5);
	lines[1] = "Array size: " + std::to_string(_count);
}

void Statistics::setSort(std::string_view sort) {
	lines[0].assign(sort.data(), sort.size());
}
void Statistics::setSize(const unsigned int size) { _text.setCharacterSize(size); }
void Statistics::setPosition(const sf::Vector2f pos) { _text.setPosition(pos); }

void Statistics::update(const ImmutableModel& model) {
	lines[2] = "Compares: " + std::to_string(model.compares());
	lines[3] = "Sets: " + std::to_string(model.sets());
	lines[4] = "Swaps: " + std::to_string(model.swaps());

	std::string txt;
	for (const auto& line : lines) txt += line + "\n";
	_text.setString(txt);
}

void Statistics::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	target.draw(_text, states);
}
