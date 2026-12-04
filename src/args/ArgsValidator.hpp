#pragma once

#include <concepts>
#include <string_view>

#include <macroses.hpp>

#include <Complexity.hpp>

#include <args/Options.hpp>

class ArgsValidator final {
  private:
	template <std::integral TNum>
	static void validateRange(TNum check, TNum minValue, TNum maxValue,
							  std::string_view name);

	static void validateComplexity(sorts::Complexity complexity);

  public:
	NO_CREATE(ArgsValidator);

	static void validate(const Options& options);
};
