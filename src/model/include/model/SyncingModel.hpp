#pragma once

#include <cstddef>
#include <mutex>
#include <stop_token>

#include <macroses.hpp>

#include <model/SyncGate.hpp>

#include <model/ImmutableModel.hpp>
#include <model/MutableModel.hpp>
#include <model/VectorModel.hpp>

class SyncingModel final : public MutableModel {
  private:
	mutable std::recursive_mutex _dataMutex;
	SyncGate                     _gate;
	std::size_t                  _lockDepth = 0;

	VectorModel _model;

	void lock();
	void unlock();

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

	void setStopToken(std::stop_token stoken) noexcept;

	struct Locked final : public ImmutableModel {
	  private:
		SyncingModel& _sm;

	  public:
		NO_COPY_MOVE(Locked);
		explicit Locked(SyncingModel& m);
		~Locked();

		[[nodiscard]] std::size_t size() const noexcept override;

		[[nodiscard]] int get(std::size_t i) const override;

		[[nodiscard]] bool markered(std::size_t i) const override;

		[[nodiscard]] std::size_t compares() const noexcept override;
		[[nodiscard]] std::size_t sets() const noexcept override;
		[[nodiscard]] std::size_t swaps() const noexcept override;
	};
};
