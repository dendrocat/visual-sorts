#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include <model/VectorModel.hpp>

#include <sorts/AlgorithmFactory.hpp>
#include <sorts/SortingAlgorithm.hpp>

using sorts::AlgorithmFactory;
using sorts::AlgorithmInfo;
using sorts::Complexity;

struct AlgorithmCase {
	std::size_t   index;
	AlgorithmInfo info;
};

std::vector<AlgorithmCase> collectAlgorithms() {
	auto& factory = AlgorithmFactory::instance();

	std::vector<AlgorithmCase> algorithms;
	for (std::size_t index = 0;; ++index) {
		auto algorithm = factory.create(index);
		if (!algorithm) break;
		algorithms.push_back({ .index = index, .info = algorithm->info() });
	}
	return algorithms;
}

class AlgorithmFactoryTest : public ::testing::Test {
  protected:
	void SetUp() override {
		AlgorithmFactory::instance().resetFilter();
		AlgorithmFactory::instance().resetIndex();
	}

	void TearDown() override {
		AlgorithmFactory::instance().resetFilter();
		AlgorithmFactory::instance().resetIndex();
	}
};

TEST_F(AlgorithmFactoryTest, FactoryContainsCorrectAlgorithms) {
	const auto algorithms = collectAlgorithms();
	for (const auto& algorithm : algorithms) {
		EXPECT_FALSE(algorithm.info.name.empty());
		EXPECT_NE(algorithm.info.complexity, Complexity::None);
	}
}

TEST_F(AlgorithmFactoryTest, OutOfRangeReturnsNull) {
	auto& factory = AlgorithmFactory::instance();
	EXPECT_EQ(factory.create(1000), nullptr);
}

TEST_F(AlgorithmFactoryTest, CreateReturnsIndependentObjects) {
	auto& factory = AlgorithmFactory::instance();
	auto  first = factory.create(0);
	auto  second = factory.create(0);

	ASSERT_NE(first, nullptr);
	ASSERT_NE(second, nullptr);
	EXPECT_NE(first.get(), second.get());
	EXPECT_EQ(first->info().name, second->info().name);
}

TEST_F(AlgorithmFactoryTest, NextReturnsAlgorithmsOnce) {
	auto& factory = AlgorithmFactory::instance();

	const auto expected = collectAlgorithms();

	std::vector<std::string> actual;
	while (auto algorithm = factory.next()) {
		actual.emplace_back(algorithm->info().name);
	}

	ASSERT_EQ(actual.size(), expected.size());
	for (std::size_t i = 0; i < expected.size(); ++i) {
		EXPECT_EQ(actual[i], expected[i].info.name);
	}
	EXPECT_EQ(factory.next(), nullptr);
}

TEST_F(AlgorithmFactoryTest, ResetIndexRestartsIteration) {
	auto& factory = AlgorithmFactory::instance();

	auto first = factory.next();
	ASSERT_NE(first, nullptr);
	const std::string firstName{ first->info().name };

	auto second = factory.next();
	ASSERT_NE(second, nullptr);
	EXPECT_NE(second->info().name, firstName);

	factory.resetIndex();
	auto restarted = factory.next();
	ASSERT_NE(restarted, nullptr);
	EXPECT_EQ(restarted->info().name, firstName);
}

TEST_F(AlgorithmFactoryTest, FilterReturnsOnlyMatchingComplexities) {
	for (const auto& filter : {
			 Complexity::Linear,
			 Complexity::NLogN,
			 Complexity::Quad,
			 Complexity::Linear | Complexity::NLogN,
			 Complexity::Linear | Complexity::Quad,
			 Complexity::NLogN | Complexity::Quad,
		 }) {
		auto& factory = AlgorithmFactory::instance();
		factory.filter(filter);
		factory.resetIndex();

		while (auto algorithm = factory.next()) {
			EXPECT_NE(algorithm->info().complexity & filter, Complexity::None);
		}
	}
}

TEST_F(AlgorithmFactoryTest, NoneFilter) {
	auto& factory = AlgorithmFactory::instance();
	factory.filter(Complexity::None);

	EXPECT_EQ(factory.next(), nullptr);
}

TEST_F(AlgorithmFactoryTest, CreateIgnoresFilter) {
	auto& factory = AlgorithmFactory::instance();
	factory.filter(Complexity::None);

	EXPECT_NE(factory.create(0), nullptr);
}
