#include <cstddef>
#include <vector>

#include <gtest/gtest.h>

#include <Random.hpp>

#include <model/VectorModel.hpp>

const std::size_t size = 100;
const std::size_t max_actions = 10;

TEST(ModelTest, Size) {
	VectorModel model{ size };
	EXPECT_EQ(model.size(), size);
}

TEST(ModelTest, Get) {
	Random      random;
	VectorModel model{ size };
	std::size_t tries = 10;
	while (tries-- > 0) {
		int val = random.get(0ul, size - 1);
		EXPECT_EQ(model.get(val), val);
	}
}

TEST(ModelTest, Compare) {
	Random      random;
	VectorModel model{ size };
	std::size_t tries = max_actions;
	while (tries-- > 0) {
		std::size_t idx1 = random.get(0ul, size - 1);
		std::size_t idx2 = random.get(0ul, size - 1);
		if (idx2 < idx1) std::swap(idx1, idx2);
		auto val1 = model.get(idx1), val2 = model.get(idx2);
		EXPECT_EQ(model.compare(val1, val2), val1 < val2);
	}
	EXPECT_EQ(model.compares(), max_actions);
}

TEST(ModelTest, Set) {
	Random      random;
	VectorModel model{ size };
	std::size_t tries = max_actions;
	while (tries-- > 0) {
		int         val = random.get(0ul, size);
		std::size_t idx = random.get(0ul, size - 1);
		model.set(idx, val);
		EXPECT_EQ(model.get(idx), val);
		EXPECT_TRUE(model.markered(idx));
	}
	EXPECT_EQ(model.sets(), max_actions);
}

TEST(ModelTest, Swap) {
	Random      random;
	VectorModel model{ size };
	std::size_t tries = max_actions;
	while (tries-- > 0) {
		std::size_t idx1 = random.get(0ul, size - 1);
		std::size_t idx2 = random.get(0ul, size - 1);
		auto        val1 = model.get(idx1), val2 = model.get(idx2);
		model.swap(idx1, idx2);
		EXPECT_EQ(model.get(idx1), val2);
		EXPECT_EQ(model.get(idx2), val1);
		EXPECT_TRUE(model.markered(idx1));
		EXPECT_TRUE(model.markered(idx2));
	}
	EXPECT_EQ(model.swaps(), max_actions);
}

TEST(ModelTest, Measures) {
	Random      random;
	std::size_t remaining = max_actions;
	std::size_t compares = 0, sets = 0, swaps = 0;
	VectorModel model{ size };
	while (remaining-- > 0) {
		auto idx1 = random.get(0ul, size - 1), idx2 = random.get(0ul, size - 1);
		++compares;
		if (model.compare(model.get(idx1), model.get(idx2))) {
			++sets;
			model.set(idx1, random.get(-100, 100));
		}
		else {
			++swaps;
			model.swap(idx1, idx2);
		}
	}
	EXPECT_EQ(model.compares(), compares);
	EXPECT_EQ(model.sets(), sets);
	EXPECT_EQ(model.swaps(), swaps);
	model.resetMeasures();
	EXPECT_EQ(model.compares(), 0);
	EXPECT_EQ(model.sets(), 0);
	EXPECT_EQ(model.swaps(), 0);
}

TEST(ModelTest, Markers) {
	Random            random;
	std::vector<bool> markered(size, false);
	VectorModel       model{ size };
	std::size_t       actions = max_actions;
	while (actions-- > 0) {
		auto idx1 = random.get(0ul, size - 1);
		markered[idx1] = true;
		model.set(idx1, size);
	}
	for (std::size_t i = 0; i < size; ++i) EXPECT_EQ(model.markered(i), markered[i]);
	model.clearMarkers();
	for (std::size_t i = 0; i < size; ++i) EXPECT_FALSE(model.markered(i));

	for (std::size_t i = 0; i < size; ++i) markered[i] = false;
	actions = max_actions;
	while (actions-- > 0) {
		auto idx1 = random.get(0ul, size - 1), idx2 = random.get(0ul, size - 1);
		markered[idx1] = markered[idx2] = true;
		model.swap(idx1, idx2);
	}
	for (std::size_t i = 0; i < size; ++i) EXPECT_EQ(model.markered(i), markered[i]);
	model.clearMarkers();
	for (std::size_t i = 0; i < size; ++i) EXPECT_FALSE(model.markered(i));
}
