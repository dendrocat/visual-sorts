#include <algorithm>
#include <array>
#include <cctype>
#include <functional>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include <model/VectorModel.hpp>

#include <sorts/AlgorithmFactory.hpp>
#include <sorts/SortingAlgorithm.hpp>

using namespace sorts;

namespace
{

void noShuffle(VectorModel& model) {
	for (std::size_t i = 0; i < model.size(); ++i) model.set(i, i);
}

void decreasingOrder(VectorModel& model) {
	for (std::size_t i = 0; i < model.size(); ++i) model.set(i, model.size() - 1 - i);
}

void constOrder(VectorModel& model) {
	for (std::size_t i = 0; i < model.size(); ++i) model.set(i, model.size());
}

void updateExpected(const VectorModel& model, std::vector<int>& expected) {
	ASSERT_EQ(model.size(), expected.size());
	for (std::size_t i = 0; i < model.size(); ++i) expected[i] = model.get(i);
	std::ranges::sort(expected);
}

std::string dump(const VectorModel& model) {
	std::string s{ std::to_string(model.size()) + " elements\n" };
	for (std::size_t i = 0; i < model.size(); ++i)
		s += std::to_string(model.get(i)) + " ";
	return s;
}

void check(const VectorModel& model, const std::vector<int>& expected) {
	ASSERT_EQ(model.size(), expected.size());
	auto model_dump = dump(model);
	for (std::size_t i = 0; i < model.size(); ++i)
		EXPECT_EQ(model.get(i), expected[i]) << "i = " << i << "\n" << model_dump;
}

void runCase(SortingAlgorithm& sorter, std::size_t size) {
	VectorModel      model{ size };
	std::vector<int> expected(size);

	auto s = sorts::AlgorithmFactory::instance().shuffler();

	const std::array<std::function<void(VectorModel&)>, 4> shuffles = {
		[&s](VectorModel& m) { s->sort(m); }, noShuffle, decreasingOrder, constOrder
	};

	for (const auto& shuffle : shuffles) {
		shuffle(model);
		updateExpected(model, expected);
		sorter.sort(model);
		check(model, expected);
		if (::testing::Test::HasFailure()) return;
	}
}

void testOne(sorts::SortingAlgorithm& sorter) {
	for (const auto size : { 2, 4, 5, 6, 10, 512, 1000 }) {
		runCase(sorter, size);
		if (::testing::Test::HasFailure()) return;
	}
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

} // namespace

TEST_P(SortTest, SortCase) {
	const auto& params = GetParam();

	auto sorter = AlgorithmFactory::instance().create(params.index);
	ASSERT_NE(sorter, nullptr);
	testOne(*sorter);
}

INSTANTIATE_TEST_SUITE_P(, SortTest, ::testing::ValuesIn(collectSorters()),
						 [](const auto& info) { return info.param.name; });
