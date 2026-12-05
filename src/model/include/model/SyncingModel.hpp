#pragma once

#include <macroses.hpp>

#include <model/SyncGate.hpp>

#include <model/ImmutableModel.hpp>
#include <model/MutableModel.hpp>
#include <model/VectorModel.hpp>

#include <cstddef>
#include <mutex>
#include <stop_token>

class SyncingModel final : public MutableModel {
  private:
	mutable std::recursive_mutex _dataMutex;
	mutable SyncGate            _gate;
	mutable std::size_t         _lockDepth = 0;

	VectorModel _model;

  public:
	NO_COPY_MOVE(SyncingModel);
	SyncingModel(std::size_t size, std::size_t gateSteps);

	[[nodiscard]] std::size_t size() const noexcept override;

	[[nodiscard]] int get(std::size_t i) const override;

	[[nodiscard]] bool compare(const int& a, const int& b) override;

	void set(std::size_t i, int value) override;
	void swap(std::size_t i, std::size_t j) override;

	void resetMeasures() override;
	void clearMarkers() override;

	[[nodiscard]] std::unique_ptr<ImmutableModel> capture() const override;

	void setStopToken(std::stop_token stoken) noexcept;

	void lock() const;
	void unlock() const;
};
