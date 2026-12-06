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

	std::atomic<std::shared_ptr<const std::string>> _algorithmName;

	std::unique_ptr<std::jthread> _thread;

	void storeName(std::string_view name);

	void tryExecuteSorts(std::stop_token stoken) noexcept;
	void executeSorts(std::stop_token stoken);

  public:
	NO_COPY_MOVE(SortingManager);

	SortingManager(SyncingModel& model, const sorts::Complexity complexity);
	~SortingManager();

	std::shared_ptr<const std::string> algorithmName();

	void start();
	void stop();
};
