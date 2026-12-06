#include <app/Scene.hpp>

#include <visual/VisualizerFactory.hpp>

Scene::Scene(std::size_t vectorSize, const visual::VisualType type) {
	_stat = std::make_unique<Statistics>(vectorSize);
	_visual = VisualizerFactory::instance().create(type, vectorSize);
	assert(_visual != nullptr);
}

void Scene::setSize(sf::Vector2u windowSize) {
	_visual->setSize({ windowSize.x * 0.90f, windowSize.y * 0.90f });
	_visual->setPosition({ windowSize.x / 2.0f, windowSize.y / 2.0f });

	_stat->setPosition({ windowSize.x * 0.01f, windowSize.y * 0.01f });
	_stat->setSize(24);
}

void Scene::setAlgorithmName(const std::string& name) { _stat->setSort(name); }

void Scene::update(ImmutableModel& model) {
	_stat->update(model);
	_visual->update(model);
}

void Scene::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	_visual->draw(target, states);
	_stat->draw(target, states);
}
