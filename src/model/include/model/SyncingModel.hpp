#pragma once

#include <macroses.hpp>

#include <model/SyncGate.hpp>
#include <model/VectorModel.hpp>

#include <cstddef>
#include <mutex>
#include <stop_token>

class SyncingModel final : public VectorModel {
  private:
	std::mutex _dataMutex;
	SyncGate   _gate;

	VectorModel _snapshot;

  public:
	NO_COPY_MOVE(SyncingModel);

	SyncingModel(const std::size_t size, const std::size_t gateSteps);

	[[nodiscard]] bool compare(const int& a, const int& b) override;

	void set(std::size_t i, int value) override;
	void swap(std::size_t i, std::size_t j) override;

	void resetMeasures() override;
	void clearMarkers() override;

	void setStopToken(std::stop_token stoken) noexcept;

	void lock();
	void unlock();

	[[nodiscard]] const VectorModel& snapshot() const;

	void updateSnapshot();
};
