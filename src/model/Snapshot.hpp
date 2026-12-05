#pragma once

#include <cstddef>
#include <utility>
#include <vector>

#include <model/ImmutableModel.hpp>

class Snapshot final : public ImmutableModel {
  private:
	std::vector<int>  _values;
	std::vector<bool> _markers;
	std::size_t       _compares, _sets, _swaps;

  public:
	Snapshot(std::vector<int> values, std::vector<bool> markers, std::size_t compares,
			 std::size_t sets, std::size_t swaps)
		: _values(std::move(values)), _markers(std::move(markers)), _compares(compares),
		  _sets(sets), _swaps(swaps) { }

	NO_COPY_MOVE(Snapshot);

	[[nodiscard]] std::size_t size() const noexcept override { return _values.size(); }

	[[nodiscard]] int get(std::size_t i) const override { return _values[i]; }

	[[nodiscard]] bool markered(std::size_t i) const override { return _markers[i]; }

	[[nodiscard]] std::size_t compares() const noexcept override { return _compares; }
	[[nodiscard]] std::size_t sets() const noexcept override { return _sets; }
	[[nodiscard]] std::size_t swaps() const noexcept override { return _swaps; }
};
