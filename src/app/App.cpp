#include <app/App.hpp>

#include <SFML/Graphics.hpp>

App::App(const Options& options) {
	_model = std::make_unique<SyncingModel>(options.vectorSize, options.gateSteps);
	_scene = std::make_unique<Scene>(*_model, options.type);
	_manager = std::make_unique<SortingManager>(*_model, options.complexity);
}

void App::start() { _manager->start(); }

struct FrameLock {
  private:
	SyncingModel& _m;

  public:
	NO_COPY_MOVE(FrameLock);
	explicit FrameLock(SyncingModel& m) noexcept : _m(m) { _m.lock(); }

	~FrameLock() { _m.unlock(); }
};

void App::update() {
	{
		FrameLock lk{ *_model };
		_scene->setAlgorithmName(_manager->algorithmName());
		_scene->update();
	}
	_model->clearMarkers();
}

void App::stop() { _manager->stop(); }

void App::run() {
	sf::VideoMode mode = sf::VideoMode::getDesktopMode();
	mode.size = mode.size * 80u / 100u;

	sf::RenderWindow window{ mode, "sfml", sf::Style::Default, sf::State::Windowed };
	window.setFramerateLimit(60);

	_scene->setSize(mode.size);
	start();

	while (window.isOpen()) {
		while (const std::optional event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) {
				stop();
				window.close();
				return;
			}
		}
		update();

		window.clear(sf::Color::Black);
		window.draw(*_scene);
		window.display();
	}
}
