#pragma once

#include <expected>
#include <string>

#include <macroses.hpp>

#include <args/Options.hpp>

class Args final {
  public:
	NO_CREATE(Args);

	static std::expected<Options, std::string> parse(int argc, const char* argv[]);
};
