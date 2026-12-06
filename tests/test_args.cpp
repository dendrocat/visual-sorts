#include <string>
#include <vector>

#include <gtest/gtest.h>

#include <Complexity.hpp>
#include <VisualType.hpp>

#include <args/Args.hpp>

namespace
{

std::expected<Options, std::string> parse(const std::vector<std::string>& args) {
	std::vector<const char*> argv;
	argv.reserve(args.size() + 1);
	argv.push_back("test");
	for (const auto& arg : args) argv.push_back(arg.c_str());

	return Args::parse(static_cast<int>(argv.size()), argv.data());
}

} // namespace

TEST(ArgumentParseTest, UnknownOption) {
	auto expectedOptions = parse({ "-e" });
	ASSERT_FALSE(expectedOptions.has_value());
	EXPECT_NE(expectedOptions.error().find("ParseError: Unknown option: '"),
			  std::string::npos);

	expectedOptions = parse({ "--error-option" });
	ASSERT_FALSE(expectedOptions.has_value());
	EXPECT_NE(expectedOptions.error().find("ParseError: Unknown option: '"),
			  std::string::npos);
}

TEST(ArgumentParseTest, HelpStopsParsing) {
	auto result = parse({ "-h", "--error-option" });
	ASSERT_TRUE(result.has_value());
	EXPECT_TRUE(result->help);
}

TEST(ArgumentParseTest, ListStopsParsing) {
	auto result = parse({ "-l", "--error-option" });
	ASSERT_TRUE(result.has_value());
	EXPECT_TRUE(result->list);
}

TEST(ArgumentParseTest, DuplicatedOption) {
	auto expectedOptions = parse({ "-t", "Bar", "-t", "Ellipse" });
	ASSERT_FALSE(expectedOptions.has_value());
	EXPECT_NE(expectedOptions.error().find("ParseError: Duplicated option: '"),
			  std::string::npos);
}

TEST(ArgumentParseTest, MissingValue) {
	auto expectedOptions = parse({ "-s" });
	ASSERT_FALSE(expectedOptions.has_value());
	EXPECT_NE(expectedOptions.error().find("ParseError: Missing value for '"),
			  std::string::npos);
}

TEST(ArgumentParseTest, NegativeNumber) {
	auto expectedOptions = parse({ "-s", "-1" });
	ASSERT_FALSE(expectedOptions.has_value());
	EXPECT_NE(expectedOptions.error().find("ParseError: Not a number: '"),
			  std::string::npos);
}
TEST(ArgumentParseTest, NumberOutOfRange) {
	auto expectedOptions = parse({ "-s", "1000000000000000000000000" });
	ASSERT_FALSE(expectedOptions.has_value());
	EXPECT_NE(expectedOptions.error().find("ParseError: Number out of range: '"),
			  std::string::npos);
}
TEST(ArgumentParseTest, TrailingCharacters) {
	auto expectedOptions = parse({ "-s", "100vvfgf0" });
	ASSERT_FALSE(expectedOptions.has_value());
	EXPECT_NE(expectedOptions.error().find("ParseError: Trailing characters"),
			  std::string::npos);
}

TEST(ArgumentParseTest, InvalidVisual) {
	auto expectedOptions = parse({ "-t", "baz" });
	ASSERT_FALSE(expectedOptions.has_value());
	EXPECT_EQ(expectedOptions.error(), "ParseError: Visual 'baz' doesn't supported");
}

TEST(ArgumentParseTest, LongAliases) {
	auto result = parse({ "--type", "Ellipse", "--size", "42", "--gate", "7" });

	ASSERT_TRUE(result.has_value());
	EXPECT_EQ(result->type, visual::VisualType::Ellipse);
	EXPECT_EQ(result->vectorSize, 42u);
	EXPECT_EQ(result->gateSteps, 7u);
}

TEST(ArgumentParseTest, AcceptsLeadingZeros) {
	auto result = parse({ "-s", "0010" });
	ASSERT_TRUE(result.has_value());
	EXPECT_EQ(result->vectorSize, 10u);
}

TEST(ArgumentValidationTest, ValidateSizeRange) {
	for (const auto& size : { "10", "50000" }) {
		auto expectedOptions = parse({ "-s", size });
		ASSERT_TRUE(expectedOptions.has_value());
		EXPECT_EQ(expectedOptions->vectorSize, std::stoull(size));
	}
}

TEST(ArgumentValidationTest, ValidateSizeOutOfRange) {
	for (const auto& size : { "9", "50001" }) {
		auto expectedOptions = parse({ "-s", size });
		ASSERT_FALSE(expectedOptions.has_value());
		EXPECT_NE(expectedOptions.error().find(
					  "ValidationError: Array size must be in [10, 50000]. Got: "),
				  std::string::npos);
	}
}

TEST(ArgumentValidationTest, ValidateGateRange) {
	for (const auto& size : { "1", "1000" }) {
		auto expectedOptions = parse({ "-g", size });
		ASSERT_TRUE(expectedOptions.has_value());
		EXPECT_EQ(expectedOptions->gateSteps, std::stoull(size));
	}
}

TEST(ArgumentValidationTest, ValidateGateOutOfRange) {
	for (const auto& size : { "0", "1001" }) {
		auto expectedOptions = parse({ "-g", size });
		ASSERT_FALSE(expectedOptions.has_value());
		EXPECT_NE(
			expectedOptions.error().find(
				"ValidationError: Operations per frame must be in [1, 1000]. Got: "),
			std::string::npos);
	}
}

TEST(ArgumentValidationTest, ValidateComplexity) {
	auto expectedOptions = parse({ "--no-quadratic", "--no-nlogn", "--no-linear" });
	ASSERT_FALSE(expectedOptions.has_value());
	EXPECT_EQ(expectedOptions.error(), "ValidationError: No sorts for execution");
}

struct ArgumentCase {
	std::string              name;
	std::vector<std::string> args;

	bool               help;
	bool               list;
	std::size_t        vectorSize;
	std::size_t        gateSteps;
	visual::VisualType type;
	sorts::Complexity  complexity;
};

class ArgumentTest : public ::testing::TestWithParam<ArgumentCase> { };

TEST_P(ArgumentTest, ArgumentCase) {
	const auto& params = GetParam();

	auto res = parse(params.args);
	ASSERT_TRUE(res.has_value());
	auto& opts = *res;

	EXPECT_EQ(opts.help, params.help);
	EXPECT_EQ(opts.list, params.list);
	EXPECT_EQ(opts.vectorSize, params.vectorSize);
	EXPECT_EQ(opts.gateSteps, params.gateSteps);
	EXPECT_EQ(opts.type, params.type);
	EXPECT_EQ(opts.complexity, params.complexity);
}

// clang-format off
INSTANTIATE_TEST_SUITE_P(, ArgumentTest,
	::testing::Values(
		ArgumentCase{ "Default", {}, false, false, 1000, 5,
			visual::VisualType::Bar, sorts::Complexity::All },
		ArgumentCase{ "Help", { "-h" }, true, false, 1000, 5,
					  visual::VisualType::Bar, sorts::Complexity::All },
		ArgumentCase{ "List", { "-l" }, false, true, 1000, 5,
					  visual::VisualType::Bar, sorts::Complexity::All },
		ArgumentCase{ "Size", { "-s", "42" }, false, false, 42, 5,
					  visual::VisualType::Bar, sorts::Complexity::All },
		ArgumentCase{ "Gate", { "-g", "500" }, false, false, 1000, 500,
					  visual::VisualType::Bar, sorts::Complexity::All },
		ArgumentCase{ "Type", { "-t", "Ellipse" }, false, false, 1000, 5,
					  visual::VisualType::Ellipse, sorts::Complexity::All },
		ArgumentCase{ "NoQuadraticSorts", { "--no-quadratic" }, false, false, 1000, 5,
					  visual::VisualType::Bar, sorts::Complexity::NLogN | sorts::Complexity::Linear },
		ArgumentCase{ "NoNLogNSorts", { "--no-nlogn" }, false, false, 1000, 5,
					  visual::VisualType::Bar, sorts::Complexity::Quad | sorts::Complexity::Linear },
		ArgumentCase{ "NoLinearSorts", { "--no-linear" }, false, false, 1000, 5,
					  visual::VisualType::Bar, sorts::Complexity::Quad | sorts::Complexity::NLogN },
		ArgumentCase{ "QuadraticSorts", { "--no-nlogn", "--no-linear" }, false, false, 1000, 5,
					  visual::VisualType::Bar, sorts::Complexity::Quad },
		ArgumentCase{ "NLogNSorts", { "--no-quadratic", "--no-linear" }, false, false, 1000, 5,
					  visual::VisualType::Bar, sorts::Complexity::NLogN },
		ArgumentCase{ "LinearSorts", { "--no-quadratic", "--no-nlogn" }, false, false, 1000, 5,
					  visual::VisualType::Bar, sorts::Complexity::Linear }
	),
	[](const ::testing::TestParamInfo<ArgumentCase>& info) { return info.param.name; }
);
// clang-format on
