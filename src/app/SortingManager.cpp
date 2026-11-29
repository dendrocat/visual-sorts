#include <app/SortingManager.hpp>

#include <chrono>
#include <functional>
#include <iostream>

#include <SortCanceledException.hpp>

#include <sorts/AlgorithmFactory.hpp>

SortingManager::SortingManager(SyncingModel& model, const sorts::Complexity complexity)
	: _model(model) {
	sorts::AlgorithmFactory::instance().filter(complexity);
}

std::string SortingManager::algorithmName() {
	auto p = _algorithmName.load(std::memory_order_acquire);
	return p ? *p : std::string{};
}

void SortingManager::start() {
	if (_thread) return;
	_thread = std::make_unique<std::jthread>(
		std::bind_front(&SortingManager::tryExecuteSorts, this));
}

void SortingManager::stop() {
	if (!_thread) return;
	_thread->request_stop();
}

void SortingManager::tryExecuteSorts(std::stop_token stoken) noexcept {
	_model.setStopToken(stoken);
	try {
		executeSorts();
	}
#ifndef NDEBUG
	catch (const SortCanceledException& e) {
		std::cerr << "\033[31m" << e.what() << "\033[0m\n";
	}
#else
	catch (const SortCanceledException&) {
	}
#endif
	catch (const std::exception& e) {
		std::cerr << "Sort failed: " << e.what() << '\n';
	}
	catch (...) {
		std::cerr << "Sort failed with unknknown exception\n";
	}
}

void SortingManager::storeName(std::string_view name) {
	_algorithmName.store(std::make_shared<const std::string>(name),
						 std::memory_order_release);
}

void SortingManager::executeSorts() {
	std::size_t idx = 0;

	auto shuffler = sorts::AlgorithmFactory::instance().shuffler();
	while (auto algo = sorts::AlgorithmFactory::instance().create(idx++)) {
		_model.clearMarkers();
		_model.resetMeasures();

		storeName(shuffler->info().name);
		shuffler->sort(_model);

		std::this_thread::sleep_for(std::chrono::seconds(2));

		_model.clearMarkers();
		_model.resetMeasures();

		storeName(algo->info().name);
		algo->sort(_model);

		std::this_thread::sleep_for(std::chrono::seconds(2));
	}
}
