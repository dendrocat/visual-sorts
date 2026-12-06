#pragma once

#include <vector>

#include <Complexity.hpp>

#include <sorts/SortingAlgorithm.hpp>

namespace sorts
{

template <std::size_t Base>
class RadixSort final : public sorts::SortingAlgorithm {
	using vi = std::vector<int>;

	int findMax(MutableModel& model) const {
		int mx = model.get(0);
		for (std::size_t i = 1; i < model.size(); ++i) {
			if (model.compare(mx, model.get(i))) mx = model.get(i);
		}
		return mx;
	}

	void countSort(MutableModel& model, vi& buf, vi& cnt, int exp) const {
		for (std::size_t i = 0; i < cnt.size(); ++i) cnt[i] = 0;

		for (std::size_t i = 0; i < model.size(); ++i) {
			cnt[(model.get(i) / exp) % Base]++;
		}

		for (std::size_t i = 1; i < Base; ++i) {
			cnt[i] += cnt[i - 1];
		}

		for (std::size_t i = model.size(); i > 0; --i) {
			auto idx = i - 1;
			auto cnt_idx = (model.get(idx) / exp) % Base;
			buf[cnt[cnt_idx] - 1] = model.get(idx);
			--cnt[cnt_idx];
		}

		for (std::size_t i = 0; i < model.size(); ++i) model.set(i, buf[i]);
	}

	static constexpr std::string_view getNameWithBase() {
		if constexpr (Base == 2) return "Radix sort (base 2)";
		if constexpr (Base == 4) return "Radix sort (base 4)";
		if constexpr (Base == 8) return "Radix sort (base 8)";
		if constexpr (Base == 10) return "Radix sort (base 10)";
		if constexpr (Base == 16) return "Radix sort (base 16)";
		if constexpr (Base == 256) return "Radix sort (base 256)";
		return "Radix sort (base N)";
	}

  public:
	[[nodiscard]] const AlgorithmInfo& info() const noexcept override {
		static AlgorithmInfo info{ .name = getNameWithBase(),
								   .complexity = Complexity::Linear };
		return info;
	}

	void sort(MutableModel& model) const override {
		std::size_t mx = static_cast<std::size_t>(findMax(model));

		vi buf(model.size(), 0), cnt(Base, 0);

		for (std::size_t exp = 1; exp <= mx; exp *= Base) {
			countSort(model, buf, cnt, exp);
		}
	}
};

}; // namespace sorts
