#pragma once

#include "sorts/SortingAlgorithm.hpp"

namespace sorts
{

class QuickSortHoare final : public SortingAlgorithm {

	std::size_t partition(MutableModel& model, const std::size_t l,
						  const std::size_t r) const {
		std::size_t i = l, j = r;

		auto pivot = model.get((l + r) / 2);
		while (1) {
			while (model.compare(model.get(i), pivot)) ++i;
			while (model.compare(pivot, model.get(j))) --j;
			if (i >= j) return j;
			model.swap(i, j);
			++i;
			--j;
		}
	}

	void quicksort(MutableModel& model, const std::size_t l, const std::size_t r) const {
		if (l >= r) return;
		std::size_t i = partition(model, l, r);
		quicksort(model, l, i);
		quicksort(model, i + 1, r);
	}

  public:
	[[nodiscard]] const AlgorithmInfo& info() const noexcept override {
		static AlgorithmInfo info{ .name = "Quick Sort Hoare",
								   .complexity = Complexity::NLogN };
		return info;
	}

	void sort(MutableModel& model) const override {
		quicksort(model, 0, model.size() - 1);
	}
};

}; // namespace sorts
