#pragma once

#include <concepts>
#include <string_view>

#include <macroses.hpp>

#include <Complexity.hpp>

#include <args/Options.hpp>

class ArgsValidator final {
	template <std::integral TNum>
	static void validateRange(const TNum& check, const TNum minValue, const TNum maxValue,
							  const std::string_view name);

	static void validateComplexity(const sorts::Complexity& complexity);

  public:
	NO_CREATE(ArgsValidator);

	static void validate(Options& options);
};
