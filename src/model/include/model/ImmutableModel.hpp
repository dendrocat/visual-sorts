#pragma once

#include <cstddef>

#include <macroses.hpp>

class ImmutableModel {
  public:
	DEFAULT_VIRTUAL_DESTRUCTOR(ImmutableModel);

	[[nodiscard]] virtual std::size_t size() const noexcept = 0;

	[[nodiscard]] virtual int  get(std::size_t i) const = 0;
	[[nodiscard]] virtual bool markered(std::size_t i) const = 0;

	[[nodiscard]] virtual std::size_t compares() const noexcept = 0;
	[[nodiscard]] virtual std::size_t sets() const noexcept = 0;
	[[nodiscard]] virtual std::size_t swaps() const noexcept = 0;
};
