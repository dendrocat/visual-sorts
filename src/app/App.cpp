#include <app/App.hpp>

#include <memory>
#include <mutex>
#include <optional>

#include <SFML/Graphics.hpp>

#include <model/ImmutableModel.hpp>

App::App(const Options& options) {
	_model = std::make_unique<SyncingModel>(options.vectorSize, options.gateSteps);
	_scene = std::make_unique<Scene>(options.vectorSize, options.type);
	_manager = std::make_unique<SortingManager>(*_model, options.complexity);
}

void App::start() { _manager->start(); }

void App::update() {
	std::unique_ptr<ImmutableModel> snapshot;
	{
		std::lock_guard lk{ *_model };
		snapshot = _model->capture();
		_model->clearMarkers();
	}

	_scene->setAlgorithmName(_manager->algorithmName());
	_scene->update(*snapshot);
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
