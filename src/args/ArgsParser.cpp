#include "ArgsParser.hpp"

#include <charconv>
#include <string>
#include <unordered_set>

#include "ArgsErrors.hpp"

#include "OptionSpec.hpp"
#include "VisualNames.hpp"

visual::VisualType ArgsParser::parseType(std::string_view sv) {
	visual::VisualType type;
	if (!visual::tryParseVisual(sv, type))
		throw ParseError("Visual '" + std::string(sv) + "' doesn't supported");
	return type;
}

std::size_t ArgsParser::parseSizeT(std::string_view sv) {
	std::size_t res;
	auto [ptr, ec] = std::from_chars(sv.begin(), sv.end(), res);

	if (ec == std::errc::invalid_argument)
		throw ParseError("Not a number: '" + std::string(sv) + "'");
	if (ec == std::errc::result_out_of_range)
		throw ParseError("Number out of range: '" + std::string(sv) + "'");
	if (ptr != sv.end())
		throw ParseError("Trailing characters in number: '" + std::string(sv) + "'");
	return res;
}

Options ArgsParser::parse(const int argc, const char* argv[]) {
	Options options;

	std::unordered_set<args::OptionId> seen;
	auto once = [&seen](const args::OptionId id, const std::string_view name) {
		if (!seen.insert(id).second)
			throw ParseError("Duplicated option: '" + std::string(name) + "'");
	};

	for (int i = 1; i < argc; ++i) {
		const std::string_view arg = argv[i];

		const auto* spec = args::findOption(arg);
		if (spec == nullptr)
			throw ParseError("Unknown option: '" + std::string(arg) + "'");

		if (spec->kind == args::OptionKind::Value) {
			if (i + 1 >= argc || args::findOption(argv[i + 1]) != nullptr)
				throw ParseError("Missing value for '" + std::string(arg) + "'");
			++i;
		}

		once(spec->id, arg);

		switch (spec->id) {
		case args::OptionId::Help:
			options.help = true;
			break;
		case args::OptionId::List:
			options.list = true;
			break;
		case args::OptionId::NoLinear:
			options.complexity &= ~sorts::Complexity::Linear;
			break;
		case args::OptionId::NoNLogN:
			options.complexity &= ~sorts::Complexity::NLogN;
			break;
		case args::OptionId::NoQuad:
			options.complexity &= ~sorts::Complexity::Quad;
			break;
		case args::OptionId::Type:
			options.type = parseType(argv[i]);
			break;
		case args::OptionId::Size:
			options.vectorSize = parseSizeT(argv[i]);
			break;
		case args::OptionId::Gate:
			options.gateSteps = parseSizeT(argv[i]);
			break;
		}
		if (options.help || options.list) break;
	}
	return options;
}
