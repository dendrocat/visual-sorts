#pragma once

#include <cstddef>
#include <memory>
#include <string>

#include <SFML/Graphics/Drawable.hpp>

#include <VisualType.hpp>

#include <model/ImmutableModel.hpp>

#include <visual/Statistics.hpp>
#include <visual/VectorVisualizer.hpp>

class Scene final : public sf::Drawable {
  private:
	std::unique_ptr<Statistics>       _stat;
	std::unique_ptr<VectorVisualizer> _visual;

  public:
	Scene(std::size_t vectorSize, visual::VisualType type);
	NO_COPY_MOVE(Scene);

	void setSize(sf::Vector2u windowSize);
	void setAlgorithmName(const std::string& name);

	void update(ImmutableModel& model);

  protected:
	void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
