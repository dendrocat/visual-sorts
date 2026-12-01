#pragma once

#include <cstddef>

#include "Complexity.hpp"
#include "VisualType.hpp"

struct Options {
	bool help;
	bool list;

	std::size_t vectorSize;
	std::size_t gateSteps;

	visual::VisualType type;

	sorts::Complexity complexity;
};
