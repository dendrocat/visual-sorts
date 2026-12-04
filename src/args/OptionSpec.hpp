#pragma once

#include <cstddef>
#include <string_view>

namespace args
{

enum class OptionKind { Flag, Value };
enum class OptionId { Help, List, Type, Size, Gate, NoLinear, NoNLogN, NoQuad };

struct OptionSpec {
	OptionKind       kind;
	std::string_view shortName;
	std::string_view longName;
	OptionId         id;

	std::string_view description;
};

inline constexpr std::size_t minVectorSize = 10;
inline constexpr std::size_t maxVectorSize = 50000;

inline constexpr std::size_t minGateSteps = 1;
inline constexpr std::size_t maxGateSteps = 1000;

inline constexpr OptionSpec specs[] = {
	{ OptionKind::Flag,  "-h", "--help",         OptionId::Help,     "Show this help"          },
	{ OptionKind::Flag,  "-l", "--list",         OptionId::List,
	 "Show available visualisation types"                                                      },

	{ OptionKind::Value, "-t", "--type",         OptionId::Type,
	 "Set visualisation type (default: Bar)"                                                   },
	{ OptionKind::Value, "-s", "--size",         OptionId::Size,
	 "Set array size [10, 50000] (default: 1000)"                                              },
	{ OptionKind::Value, "-g", "--gate",         OptionId::Gate,
	 "Set operations per frame [1, 1000] (default: 5)"                                         },
	{ OptionKind::Flag,  "",   "--no-linear",    OptionId::NoLinear, "Disable linear sorts"    },
	{ OptionKind::Flag,  "",   "--no-nlogn",     OptionId::NoNLogN,  "Disable logarithm sorts" },
	{ OptionKind::Flag,  "",   "--no-quadratic", OptionId::NoQuad,
	 "Disable quadratic sorts"                                                                 }
};

inline constexpr const OptionSpec* findOption(const std::string_view name) {
	for (const auto& spec : specs) {
		if (!spec.shortName.empty() && name == spec.shortName) return &spec;
		if (!spec.longName.empty() && name == spec.longName) return &spec;
	}
	return nullptr;
}

inline constexpr const OptionSpec* findOption(const OptionId id) {
	for (const auto& spec : specs) {
		if (spec.id == id) return &spec;
	}
	return nullptr;
}

} // namespace args
