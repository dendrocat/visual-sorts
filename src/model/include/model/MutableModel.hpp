#pragma once

#include <cstddef>
#include <memory>

#include <macroses.hpp>

class ImmutableModel;

class MutableModel {
  public:
	DEFAULT_VIRTUAL_DESTRUCTOR(MutableModel);

	[[nodiscard]] virtual std::size_t size() const noexcept = 0;

	[[nodiscard]] virtual int get(std::size_t i) const = 0;

	[[nodiscard]] virtual bool compare(const int& a, const int& b) = 0;

	virtual void set(std::size_t i, int val) = 0;
	virtual void swap(std::size_t i, std::size_t j) = 0;

	virtual void resetMeasures() = 0;

	virtual void clearMarkers() = 0;

	[[nodiscard]] virtual std::unique_ptr<ImmutableModel> capture() const = 0;
};
