#pragma once

#include <memory>

#include <args/Options.hpp>
#include <model/SyncingModel.hpp>

#include <app/Scene.hpp>
#include <app/SortingManager.hpp>

class App final {
  private:
	std::unique_ptr<SyncingModel> _model;

	std::unique_ptr<Scene>          _scene;
	std::unique_ptr<SortingManager> _manager;

	std::shared_ptr<const std::string> _algorithmName;

	void start();
	void update();
	void stop();

  public:
	App(const Options& options);
	NO_COPY_MOVE(App);

	void run();
};
