#pragma once

#include <atomic>
#include <memory>
#include <string>
#include <string_view>
#include <thread>

#include <Complexity.hpp>

#include <model/SyncingModel.hpp>

class SortingManager final {
  private:
	SyncingModel& _model;

	std::unique_ptr<std::jthread> _thread;

	std::atomic<std::shared_ptr<const std::string>> _algorithmName;

	void storeName(std::string_view name);

	void tryExecuteSorts(std::stop_token stoken) noexcept;
	void executeSorts();

  public:
	NO_COPY_MOVE(SortingManager);

	SortingManager(SyncingModel& model, const sorts::Complexity complexity);

	std::string algorithmName();

	void start();
	void stop();
};
