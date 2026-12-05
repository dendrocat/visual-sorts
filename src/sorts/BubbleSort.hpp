#pragma once

#include "sorts/SortingAlgorithm.hpp"

namespace sorts
{

class BubbleSort final : public SortingAlgorithm {
  public:
	[[nodiscard]] const AlgorithmInfo& info() const noexcept override {
		static AlgorithmInfo info{ .name = "Bubble Sort",
								   .complexity = Complexity::Quad };
		return info;
	}

	void sort(MutableModel& model) const override {
		bool flag = true;
		for (std::size_t i = 0; flag && i < model.size() - 1; ++i) {
			flag = false;
			for (std::size_t j = 0; j < model.size() - i - 1; ++j) {
				if (model.compare(model.get(j), model.get(j + 1))) continue;
				model.swap(j, j + 1);
				flag = true;
			}
		}
	}
};

}; // namespace sorts
