#pragma once

#include <cstddef>
#include <vector>

#include <SFML/Graphics/RectangleShape.hpp>

#include <visual/VectorVisualizer.hpp>

class Bar final : public VectorVisualizer {
  private:
	sf::RectangleShape              _rect;
	std::vector<sf::RectangleShape> _bars;

	void onSetSize() override;
	void onDraw(sf::RenderTarget& target, sf::RenderStates states) const override;

  public:
	explicit Bar(std::size_t count);

	void update(const ImmutableModel& model) override;
};
