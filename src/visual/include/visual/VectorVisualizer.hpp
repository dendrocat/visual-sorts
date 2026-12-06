#pragma once

#include <cstddef>

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Transformable.hpp>
#include <SFML/System/Vector2.hpp>

#include <macroses.hpp>

#include <model/ImmutableModel.hpp>

class VectorVisualizer : public sf::Drawable {
  protected:
	std::size_t _count;

	sf::Transformable _transform;
	sf::Vector2f      _size;

	sf::Color getColor(std::size_t i);

	virtual void onSetSize() = 0;
	virtual void onDraw(sf::RenderTarget& target, sf::RenderStates states) const = 0;

  public:
	explicit VectorVisualizer(std::size_t count);
	NO_COPY_MOVE(VectorVisualizer);
	DEFAULT_VIRTUAL_DESTRUCTOR(VectorVisualizer);

	void setSize(const sf::Vector2f& size);
	void setPosition(const sf::Vector2f& position);

	virtual void update(const ImmutableModel& model) = 0;

	void draw(sf::RenderTarget& target, sf::RenderStates states) const final;
};
