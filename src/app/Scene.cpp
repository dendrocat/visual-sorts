#include <app/Scene.hpp>

#include <visual/VisualizerFactory.hpp>

Scene::Scene(const visual::VisualType type, const std::size_t vectorSize,
			 const std::size_t gateSteps, const sorts::Complexity complexity)
	: _model(std::make_unique<SyncingModel>(vectorSize, gateSteps)), _snapshot(vectorSize) {
	_sorting = std::make_unique<SortingManager>(*_model, complexity);

	_stat = std::make_unique<Statistics>(_snapshot);
	_visual = VisualizerFactory::instance().create(type, _snapshot);
}

void Scene::setSize(sf::Vector2u windowSize) {
	_visual->setSize({ windowSize.x * 0.90f, windowSize.y * 0.90f });
	_visual->setPosition({ windowSize.x / 2.0f, windowSize.y / 2.0f });

	_stat->setPosition({ windowSize.x * 0.01f, windowSize.y * 0.01f });
	_stat->setSize(24);
}

void Scene::start() { _sorting->start(); }

void Scene::update() {
	_model->lock();
	_model->copyTo(_snapshot);
	_model->clearMarkers();
	_stat->setSort(_sorting->algorithmName());
	_stat->update();
	_visual->update();
	_model->unlock();
}

void Scene::close() { _sorting->stop(); }

void Scene::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	_visual->draw(target, states);
	_stat->draw(target, states);
}
