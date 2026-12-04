#pragma once

#include <cstddef>

#include "Complexity.hpp"
#include "VisualType.hpp"

struct Options {
	bool help = false;
	bool list = false;

	std::size_t vectorSize = 1000;
	std::size_t gateSteps = 5;

	visual::VisualType type = visual::VisualType::Bar;

	sorts::Complexity complexity = sorts::Complexity::All;
};
