#pragma once

#include <cstddef>
#include <vector>

#include <macroses.hpp>

class VectorModel {
  private:
	std::vector<int>  _container;
	std::vector<bool> _markers;
	std::size_t       _compares, _sets, _swaps;

  public:
	NO_COPY_MOVE(VectorModel);
	virtual ~VectorModel() = default;

	VectorModel(std::size_t size);

	[[nodiscard]] std::size_t size() const noexcept;

	[[nodiscard]] int get(std::size_t i) const;

	[[nodiscard]] virtual bool compare(const int& a, const int& b);

	virtual void set(std::size_t i, int val);
	virtual void swap(std::size_t i, std::size_t j);

	[[nodiscard]] std::size_t compares() const;
	[[nodiscard]] std::size_t sets() const;
	[[nodiscard]] std::size_t swaps() const;

	virtual void resetMeasures();

	[[nodiscard]] bool markered(std::size_t i) const;

	virtual void clearMarkers();

	virtual void copyTo(VectorModel& other) const;
};
