#pragma once

#include <macroses.hpp>

#include <cstddef>
#include <vector>

class VectorModel {
  private:
	std::vector<int>  _container;
	std::vector<bool> _markers;
	int               _compares, _sets, _swaps;

  public:
	NO_COPY_MOVE(VectorModel);
	virtual ~VectorModel() = default;

	VectorModel(std::size_t size);

	[[nodiscard]] std::size_t size() const noexcept;

	[[nodiscard]] int get(std::size_t i) const;

	[[nodiscard]] bool virtual compare(const int& a, const int& b);

	void virtual set(std::size_t i, int val);
	void virtual swap(std::size_t i, std::size_t j);

	[[nodiscard]] int compares() const;
	[[nodiscard]] int sets() const;
	[[nodiscard]] int swaps() const;

	void resetMeasures();

	[[nodiscard]] bool markered(std::size_t i) const;

	void clearMarkers();
};
