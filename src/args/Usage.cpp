#include <args/Usage.hpp>

#include <cstddef>
#include <format>
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>

#include <args/Options.hpp>

#include "OptionSpec.hpp"
#include "VisualNames.hpp"

void Usage::help() noexcept {
	constexpr std::size_t W = 28;

	auto left = [](const args::OptionSpec& spec) {
		std::string s;
		if (!spec.shortName.empty()) s += spec.shortName;
		if (!spec.shortName.empty() && !spec.longName.empty()) s += ", ";
		if (!spec.longName.empty()) s += spec.longName;
		return s;
	};
	auto row = [](std::string_view left, std::string_view right) {
		std::cout << "  " << std::left << std::setw(W) << left << right << "\n";
	};
	std::cout << "Usage: visual-sort\n";
	std::cout << "Options:\n";
	for (const auto& spec : args::specs) row(left(spec), spec.description);

	std::cout << "\nExample:\n";
	std::cout << "  visual-sort ";
	Options options;
	auto    type = args::findOption(args::OptionId::Type);
	std::cout << std::format("{} {}", type->shortName, visual::nameOf(options.type))
			  << " ";
	auto size = args::findOption(args::OptionId::Size);
	std::cout << size->shortName << " " << options.vectorSize << " ";
	auto gate = args::findOption(args::OptionId::Gate);
	std::cout << gate->shortName << " " << options.gateSteps << "\n";
}

void Usage::list() noexcept {
	std::cout << "Available visualisation types:\n";
	for (const auto& vs : visual::visuals) {
		std::cout << "  " << vs.name << "\n";
	}
}
