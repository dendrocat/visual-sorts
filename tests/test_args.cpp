#include <gtest/gtest.h>

#include <Complexity.hpp>
#include <VisualType.hpp>

#include <args/Args.hpp>

TEST(ArgumentParseTest, UnknownOption) {
	const int   argc = 3;
	const char* argv[] = { "", "-v", "Bar" };
	auto        expectedOptions = Args::parse(argc, argv);
	EXPECT_EQ(expectedOptions.has_value(), false);
	EXPECT_EQ(expectedOptions.error(),
			  "ParseError: Unknown option: '" + std::string(argv[1]) + "'");
}

TEST(ArgumentParseTest, DuplicatedOption) {
	const int   argc = 5;
	const char* argv[] = { "", "-t", "Bar", "-t", "Ellipse" };
	auto        expectedOptions = Args::parse(argc, argv);
	EXPECT_EQ(expectedOptions.has_value(), false);
	EXPECT_EQ(expectedOptions.error(),
			  "ParseError: Duplicated option: '" + std::string(argv[1]) + "'");
}

TEST(ArgumentParseTest, MissingValue) {
	const int   argc = 2;
	const char* argv[] = { "", "-s" };
	auto        expectedOptions = Args::parse(argc, argv);
	EXPECT_EQ(expectedOptions.has_value(), false);
	EXPECT_EQ(expectedOptions.error(),
			  "ParseError: Missing value for '" + std::string(argv[1]) + "'");
}

TEST(ArgumentParseTest, NegativeNumber) {
	const int   argc = 3;
	const char* argv[] = { "", "-s", "-1" };
	auto        expectedOptions = Args::parse(argc, argv);
	EXPECT_EQ(expectedOptions.has_value(), false);
	EXPECT_EQ(expectedOptions.error(),
			  "ParseError: Not a number: '" + std::string(argv[2]) + "'");
}
TEST(ArgumentParseTest, NumberOutOfRange) {
	const int   argc = 3;
	const char* argv[] = {
		"", "-s",
		"10000000000000000000000000000000000000000000000000000000000000000000000000000000"
		"00000000000000000000000000000000000000000000000000000000000000000000000000000000"
		"00000000000000000000000000000000000000000000000000000000000000000000000000000000"
		"00000000000000000000000000000000000000000000000000000000000000000000000000000000"
		"00000000000000000000000000000000000000000000000000000000000000000000000000000000"
		"00000000000000000000000000000000000000000000000000000000000000000000000000000000"
		"00000000000000000000000000000000000000000000000000000000000000000000000000000000"
		"00000000000000000000000000000000000000000000000000000000000000000000000000000000"
		"00000000000000000000000000000000000000000000000000000000000000000000000000000000"
		"00000000000000000000000000000000000000000000000000000000000000000000000000000000"
		"00000000000000000000000000000000000000000000000000000000000000000000000000000000"
		"00000000000000000000000000000000000000000000000000000000000000000000000000000000"
		"00000000000000000000000000000000000000000000000000000000000000000000000000000000"
	};
	auto expectedOptions = Args::parse(argc, argv);
	EXPECT_EQ(expectedOptions.has_value(), false);
	EXPECT_EQ(expectedOptions.error(),
			  "ParseError: Number out of range: '" + std::string(argv[2]) + "'");
}
TEST(ArgumentParseTest, TrailingCharecters) {
	const int   argc = 3;
	const char* argv[] = { "", "-s", "100vvfgf0" };
	auto        expectedOptions = Args::parse(argc, argv);
	EXPECT_EQ(expectedOptions.has_value(), false);
	EXPECT_EQ(expectedOptions.error(), "ParseError: Trailing characters in number: '" +
										   std::string(argv[2]) + "'");
}

TEST(ArgumentParseTest, InvalidVisual) {
	const int   argc = 3;
	const char* argv[] = { "", "-t", "baz" };
	auto        expectedOptions = Args::parse(argc, argv);
	EXPECT_EQ(expectedOptions.has_value(), false);
	EXPECT_EQ(expectedOptions.error(),
			  "ParseError: Visual '" + std::string(argv[2]) + "' doesn't supported");
}

TEST(ArgumentValidationTest, ValidateSizeRange) {
	for (const auto& size : { "9", "50001" }) {
		const int   argc = 3;
		const char* argv[] = { "", "-s", size };
		auto        expectedOptions = Args::parse(argc, argv);
		EXPECT_EQ(expectedOptions.has_value(), false);
		EXPECT_EQ(expectedOptions.error(),
				  "ValidationError: Array size must be in [10, 50000]. Got: " +
					  std::string(size));
	}
}

TEST(ArgumentValidationTest, ValidateGateRange) {
	for (const auto& size : { "0", "1001" }) {
		const int   argc = 3;
		const char* argv[] = { "", "-g", size };
		auto        expectedOptions = Args::parse(argc, argv);
		EXPECT_EQ(expectedOptions.has_value(), false);
		EXPECT_EQ(expectedOptions.error(),
				  "ValidationError: Operations per frame must be in [1, 1000]. Got: " +
					  std::string(size));
	}
}

TEST(ArgumentValidationTest, ValidateComplexity) {
	const int   argc = 4;
	const char* argv[] = { "", "--no-quadratic", "--no-nlogn", "--no-linear" };
	auto        expectedOptions = Args::parse(argc, argv);
	EXPECT_EQ(expectedOptions.has_value(), false);
	EXPECT_EQ(expectedOptions.error(), "ValidationError: No sorts for execution");
}

struct ArgumentCase {
	std::string              name;
	std::vector<std::string> args;

	bool               help;
	bool               list;
	int                vectorSize;
	int                gateSteps;
	visual::VisualType type;
	sorts::Complexity  complexity;
};

class ArgumentTest : public ::testing::TestWithParam<ArgumentCase> { };

TEST_P(ArgumentTest, ArgumentCase) {
	std::vector<const char*> argv;
	argv.push_back("");
	for (auto& a : GetParam().args) argv.push_back(a.c_str());

	auto res = Args::parse(static_cast<int>(argv.size()), argv.data());
	ASSERT_TRUE(res.has_value()) << res.error();
	auto& opts = *res;

	const auto& params = GetParam();
	EXPECT_EQ(opts.help, params.help);
	EXPECT_EQ(opts.list, params.list);
	EXPECT_EQ(opts.vectorSize, params.vectorSize);
	EXPECT_EQ(opts.gateSteps, params.gateSteps);
	EXPECT_EQ(opts.type, params.type);
	EXPECT_EQ(opts.complexity, params.complexity);
}

// clang-format off
INSTANTIATE_TEST_SUITE_P(
	Args, ArgumentTest,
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
