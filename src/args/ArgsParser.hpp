#pragma once

#include <cstddef>
#include <string_view>

#include <macroses.hpp>

#include <args/Options.hpp>

class ArgsParser final {
  private:
	static visual::VisualType parseType(std::string_view sv);
	static std::size_t        parseSizeT(std::string_view sv);

  public:
	NO_CREATE(ArgsParser);

	[[nodiscard]] static Options parse(const int argc, const char* argv[]);
};
