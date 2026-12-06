#pragma once

#include <string_view>

#include <macroses.hpp>

#include <Complexity.hpp>

#include <model/MutableModel.hpp>

namespace sorts
{

struct AlgorithmInfo {
	std::string_view name;

	Complexity complexity;
};

class SortingAlgorithm {
  public:
	DEFAULT_CONSTRUCTOR(SortingAlgorithm);
	NO_COPY_MOVE(SortingAlgorithm);
	DEFAULT_VIRTUAL_DESTRUCTOR(SortingAlgorithm);

	[[nodiscard]] virtual const AlgorithmInfo& info() const noexcept = 0;

	virtual void sort(MutableModel& model) const = 0;
};

}; // namespace sorts
