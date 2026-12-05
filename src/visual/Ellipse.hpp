#pragma once

#include <cstddef>
#include <vector>

#include <SFML/Graphics/CircleShape.hpp>

#include <visual/VectorVisualizer.hpp>

class Ellipse final : public VectorVisualizer {
  private:
	int max_dist = 0;
	struct Point {
		sf::CircleShape circle;
		float           start;
		float           t = 0.f;

		sf::Vector2f getPosition() { return circle.getPosition(); }
		void         setPosition(sf::Vector2f pos) { circle.setPosition(pos); }
	};
	std::vector<Point> _points;

	const float _radius = 1;
	float       a, b;
	float       angle_step;

	sf::Vector2f getPosition(float r, const float angle);

	void onSetSize() override;
	void onDraw(sf::RenderTarget& target, sf::RenderStates states) const override;

  public:
	explicit Ellipse(std::size_t count);

	void update(const ImmutableModel& model) override;
};
