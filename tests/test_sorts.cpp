#include <algorithm>
#include <cctype>
#include <iostream>
#include <vector>

#include <gtest/gtest.h>

#include <args/Args.hpp>

#include <model/VectorModel.hpp>

#include <sorts/AlgorithmFactory.hpp>
#include <sorts/SortingAlgorithm.hpp>

using namespace sorts;

bool isSorted(const VectorModel& model) {
	for (std::size_t i = 0; i < model.size(); ++i)
		if (model.get(i) != static_cast<int>(i)) return false;
	return true;
}

bool runCase(SortingAlgorithm& sorter, std::size_t size, const std::string_view& desc) {
	VectorModel model{ size };

	auto s = sorts::AlgorithmFactory::instance().shuffler();

	s->sort(model);
	sorter.sort(model);

	if (isSorted(model)) {
		return true;
	}

	std::cerr << "FAILED: " << desc << ", size = " << size << "\n  got: ";
	for (std::size_t i = 0; i < model.size(); ++i) std::cerr << model.get(i) << ' ';
	std::cerr << '\n';
	return false;
}

bool testOne(sorts::SortingAlgorithm& sorter) {
	bool success = true;

	for (const auto size : { 2, 4, 5, 6, 10, 512, 1000 }) {
		std::string desc = std::to_string(size) + " elements";
		if (!runCase(sorter, size, desc)) {
			success = false;
			break;
		}
	}
	return success;
}

struct SortCase {
	std::size_t index;
	std::string name;
};

std::vector<SortCase> collectSorters() {
	std::vector<SortCase> entries;

	auto&       f = AlgorithmFactory::instance();
	std::size_t idx = 0;
	while (auto sorter = f.create(idx)) {
		std::string name{ sorter->info().name };
		std::replace_if(
			name.begin(), name.end(),
			[](unsigned char c) { return !(std::isalnum(c) || c == '_'); }, '_');
		entries.emplace_back(idx++, name);
	}
	return entries;
}

class SortTest : public ::testing::TestWithParam<SortCase> { };

TEST_P(SortTest, SortCase) {
	const auto& params = GetParam();

	auto sorter = AlgorithmFactory::instance().create(params.index);
	ASSERT_NE(sorter, nullptr);
	EXPECT_EQ(testOne(*sorter), true);
}

INSTANTIATE_TEST_SUITE_P(Sorts, SortTest, ::testing::ValuesIn(collectSorters()),
						 [](const auto& info) { return info.param.name; });
