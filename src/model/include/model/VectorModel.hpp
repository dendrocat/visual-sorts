#pragma once

#include <cstddef>
#include <vector>

#include <macroses.hpp>

#include <model/ImmutableModel.hpp>
#include <model/MutableModel.hpp>

class VectorModel final : public MutableModel, public ImmutableModel {
  private:
	std::vector<int>  _container;
	std::vector<bool> _markers;
	std::size_t       _compares, _sets, _swaps;

  public:
	NO_COPY_MOVE(VectorModel);
	DEFAULT_VIRTUAL_DESTRUCTOR(VectorModel);

	VectorModel(std::size_t size);

	[[nodiscard]] std::size_t size() const noexcept override;

	[[nodiscard]] int get(std::size_t i) const override;

	[[nodiscard]] bool compare(const int& a, const int& b) override;

	void set(std::size_t i, int val) override;
	void swap(std::size_t i, std::size_t j) override;

	void resetMeasures() override;

	void clearMarkers() override;

	[[nodiscard]] std::size_t compares() const noexcept override;
	[[nodiscard]] std::size_t sets() const noexcept override;
	[[nodiscard]] std::size_t swaps() const noexcept override;

	[[nodiscard]] bool markered(std::size_t i) const override;
};
