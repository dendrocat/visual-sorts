#include <gtest/gtest.h>

#include <iostream>
#include <sstream>
#include <string>

#include <args/Usage.hpp>

namespace
{

std::string captureOutput(void (*usageFunction)()) {
	std::ostringstream out;
	std::streambuf*    old = std::cout.rdbuf(out.rdbuf());
	struct RestoreBuf {
		std::streambuf* b;
		~RestoreBuf() { std::cout.rdbuf(b); }
	} restore{ old };
	usageFunction();
	std::cout.rdbuf(old);
	return out.str();
}

} // namespace

TEST(UsageTest, HelpContainsOptions) {
	const std::string output = captureOutput(&Usage::help);
	EXPECT_NE(output.find("Usage:"), std::string::npos);
	EXPECT_NE(output.find("--help"), std::string::npos);
	EXPECT_NE(output.find("--list"), std::string::npos);
	EXPECT_NE(output.find("--type"), std::string::npos);
	EXPECT_NE(output.find("--size"), std::string::npos);
	EXPECT_NE(output.find("--gate"), std::string::npos);
	EXPECT_NE(output.find("--no-linear"), std::string::npos);
	EXPECT_NE(output.find("--no-nlogn"), std::string::npos);
	EXPECT_NE(output.find("--no-quadratic"), std::string::npos);
	EXPECT_NE(output.find("Bar"), std::string::npos);
}

TEST(UsageTest, ListContainsVisualTypes) {
	const std::string output = captureOutput(&Usage::list);
	EXPECT_NE(output.find("Bar"), std::string::npos);
	EXPECT_NE(output.find("Ellipse"), std::string::npos);
}
