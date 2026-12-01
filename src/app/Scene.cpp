#include <app/Scene.hpp>

#include <visual/VisualizerFactory.hpp>

Scene::Scene(const visual::VisualType type, const std::size_t vectorSize,
			 const std::size_t gateSteps, const sorts::Complexity complexity)
	: _model(std::make_unique<SyncingModel>(vectorSize, gateSteps)) {
	_sorting = std::make_unique<SortingManager>(*_model, complexity);

	_stat = std::make_unique<Statistics>(*_model);
	_visual = VisualizerFactory::instance().create(type, *_model);
}

void Scene::setSize(sf::Vector2u windowSize) {
	_visual->setSize({ windowSize.x * 0.90f, windowSize.y * 0.90f });
	_visual->setPosition({ windowSize.x / 2.0f, windowSize.y / 2.0f });

	_stat->setPosition({ windowSize.x * 0.01f, windowSize.y * 0.01f });
	_stat->setSize(24);
}

void Scene::start() { _sorting->start(); }

struct FrameLock {
  private:
	SyncingModel& _m;

  public:
	NO_COPY_MOVE(FrameLock);
	explicit FrameLock(SyncingModel& m) noexcept : _m(m) { _m.lock(); }

	~FrameLock() { _m.unlock(); }
};

void Scene::update() {
	{
		FrameLock lk{ *_model };
		_stat->setSort(_sorting->algorithmName());
		_stat->update();
		_visual->update();
	}
	_model->clearMarkers();
}

void Scene::close() { _sorting->stop(); }

void Scene::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	_visual->draw(target, states);
	_stat->draw(target, states);
}
