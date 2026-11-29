#pragma once

#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Text.hpp>

#include <macroses.hpp>

#include <FontNotFoundException.hpp>

#include <model/VectorModel.hpp>

class Statistics final : public sf::Drawable {
	const VectorModel& _model;

	sf::Font _font;
	sf::Text _text;

	std::vector<std::string> lines;

  public:
	Statistics(const VectorModel& model);
	NO_COPY_MOVE(Statistics);

	void setSort(const std::string sort);
	void setSize(const unsigned int size);
	void setPosition(const sf::Vector2f pos);

	void update();

	void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
