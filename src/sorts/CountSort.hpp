#pragma once

#include <vector>

#include <Complexity.hpp>

#include <sorts/SortingAlgorithm.hpp>

namespace sorts
{

class CountSort final : public SortingAlgorithm {
	using vi = std::vector<int>;
	int findMax(MutableModel& model) const {
		int mx = model.get(0);
		for (std::size_t i = 1; i < model.size(); ++i)
			if (model.compare(mx, model.get(i))) mx = model.get(i);
		return mx;
	}

  public:
	[[nodiscard]] const AlgorithmInfo& info() const noexcept override {
		static AlgorithmInfo info{ .name = "Count sort",
								   .complexity = Complexity::Linear };
		return info;
	}

	void sort(MutableModel& model) const override {
		std::size_t mx = static_cast<std::size_t>(findMax(model));

		vi cnt(mx + 1, 0), buf(model.size(), 0);
		for (std::size_t i = 0; i < model.size(); ++i) cnt[model.get(i)]++;

		for (std::size_t i = 1; i <= mx; ++i) cnt[i] += cnt[i - 1];

		for (std::size_t i = model.size(); i > 0; --i) {
			buf[cnt[model.get(i - 1)] - 1] = model.get(i - 1);
			cnt[model.get(i - 1)]--;
		}
		for (std::size_t i = 0; i < model.size(); ++i) {
			model.set(i, buf[i]);
		}
	}
};

}; // namespace sorts
