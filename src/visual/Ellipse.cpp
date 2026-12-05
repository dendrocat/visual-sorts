#include "Ellipse.hpp"

#include <cmath>
#include <numbers>

Ellipse::Ellipse(std::size_t count) : VectorVisualizer(count), _points(count) {
	for (std::size_t i = 0; i < _points.size(); ++i) {
		auto& p = _points[i];
		p.circle.setRadius(_radius);
		p.circle.setOrigin({ _radius, _radius });
		p.circle.setFillColor(getColor(i));
	}
	static constexpr float pi = std::numbers::pi_v<float>;
	angle_step = 2 * pi / count;
}

sf::Vector2f Ellipse::getPosition(float r, const float angle) {
	return { r * std::cos(angle) * this->a, r * std::sin(angle) * this->b };
}

void Ellipse::onSetSize() {
	this->a = _size.x / 2, this->b = _size.y / 2;

	for (std::size_t i = 0; i < _points.size(); ++i) {
		const float angle = angle_step * i;
		_points[i].setPosition(getPosition(1, angle));
	}
}

void Ellipse::onDraw(sf::RenderTarget& target, sf::RenderStates states) const {
	for (const auto& p : _points) target.draw(p.circle, states);
}

void Ellipse::update(const ImmutableModel& model) {
	max_dist = model.size();

	for (std::size_t i = 0; i < _count; ++i) {
		if (!model.markered(i)) continue;
		auto& p = _points[model.get(i)];

		p.t = std::abs(model.get(i) - static_cast<int>(i)) / static_cast<float>(max_dist);
		p.t = std::min(1.f, 1 - p.t);

		p.setPosition(getPosition(p.t, angle_step * i));
	}
}
