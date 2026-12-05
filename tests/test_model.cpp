#include <cstddef>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include <Random.hpp>

#include <model/ImmutableModel.hpp>
#include <model/VectorModel.hpp>

class ModelTest : public ::testing::Test {
  protected:
	static constexpr std::size_t SIZE = 100;
	static constexpr std::size_t MAX_ACTIONS = 10;

	Random      random;
	std::size_t randomIndex() { return random.get(0ul, SIZE - 1); }

	void expectMarkers(VectorModel& model, const std::vector<bool>& markers) {
		auto snapshot = model.capture();
		for (std::size_t i = 0; i < model.size(); ++i)
			EXPECT_EQ(snapshot->markered(i), markers[i]);
	}
};

TEST_F(ModelTest, Size) {
	VectorModel model{ SIZE };
	EXPECT_EQ(model.size(), SIZE);
}

TEST_F(ModelTest, InitialContents) {
	for (const std::size_t size : { 1u, 2u, 16u, 256u }) {
		VectorModel model{ size };
		ASSERT_EQ(model.size(), size);
		for (std::size_t i = 0; i < size; ++i) {
			EXPECT_EQ(model.get(i), static_cast<int>(i));
		}
	}
}

TEST_F(ModelTest, Get) {
	VectorModel model{ SIZE };
	for (std::size_t i = 0; i < MAX_ACTIONS; ++i) {
		const auto idx = randomIndex();
		EXPECT_EQ(model.get(idx), static_cast<int>(idx));
	}
}

TEST_F(ModelTest, CompareReturnsLess) {
	VectorModel model{ SIZE };
	for (std::size_t i = 0; i < MAX_ACTIONS; ++i) {
		auto idx1 = randomIndex(), idx2 = randomIndex();
		if (idx2 < idx1) std::swap(idx1, idx2);

		auto val1 = model.get(idx1), val2 = model.get(idx2);
		EXPECT_EQ(model.compare(val1, val2), val1 < val2);
	}
}

TEST_F(ModelTest, SetChangesValue) {
	VectorModel model{ SIZE };
	for (std::size_t i = 0; i < MAX_ACTIONS; ++i) {
		const auto idx = randomIndex();
		model.set(idx, -100);

		EXPECT_EQ(model.get(idx), -100);
		auto snapshot = model.capture();
		EXPECT_TRUE(snapshot->markered(idx));
	}
}

TEST_F(ModelTest, SwapExchangesValues) {
	VectorModel model{ SIZE };
	for (std::size_t i = 0; i < MAX_ACTIONS; ++i) {
		const auto idx1 = randomIndex(), idx2 = randomIndex();
		const auto val1 = model.get(idx1), val2 = model.get(idx2);
		model.swap(idx1, idx2);

		EXPECT_EQ(model.get(idx1), val2);
		EXPECT_EQ(model.get(idx2), val1);
		auto snapshot = model.capture();
		EXPECT_TRUE(snapshot->markered(idx1));
		EXPECT_TRUE(snapshot->markered(idx2));
	}
}

TEST_F(ModelTest, Measures) {
	std::size_t compares = 0, sets = 0, swaps = 0;
	VectorModel model{ SIZE };
	for (std::size_t i = 0; i < MAX_ACTIONS; ++i) {
		const auto idx1 = randomIndex(), idx2 = randomIndex();
		++compares;
		if (model.compare(model.get(idx1), model.get(idx2))) {
			++sets;
			model.set(idx1, SIZE);
		}
		else {
			++swaps;
			model.swap(idx1, idx2);
		}
	}
	auto snapshot = model.capture();
	EXPECT_EQ(snapshot->compares(), compares);
	EXPECT_EQ(snapshot->sets(), sets);
	EXPECT_EQ(snapshot->swaps(), swaps);
	model.resetMeasures();
	snapshot = model.capture();
	EXPECT_EQ(snapshot->compares(), 0);
	EXPECT_EQ(snapshot->sets(), 0);
	EXPECT_EQ(snapshot->swaps(), 0);
}

TEST_F(ModelTest, MarkersSet) {
	VectorModel       model{ SIZE };
	std::vector<bool> markered(SIZE, false);
	for (std::size_t i = 0; i < MAX_ACTIONS; ++i) {
		const auto idx = randomIndex();
		markered[idx] = true;
		model.set(idx, SIZE);
	}
	expectMarkers(model, markered);
}

TEST_F(ModelTest, MarkersSwap) {
	VectorModel       model{ SIZE };
	std::vector<bool> markered(SIZE, false);
	for (std::size_t i = 0; i < MAX_ACTIONS; ++i) {
		const auto idx1 = randomIndex(), idx2 = randomIndex();
		markered[idx1] = markered[idx2] = true;
		model.swap(idx1, idx2);
	}
	expectMarkers(model, markered);
}

TEST_F(ModelTest, MarkersDrop) {
	VectorModel       model{ SIZE };
	std::vector<bool> markered(SIZE, false);
	for (std::size_t i = 0; i < MAX_ACTIONS; ++i) {
		const auto idx = randomIndex();
		markered[idx] = true;
		model.set(idx, SIZE);
	}
	for (std::size_t i = 0; i < MAX_ACTIONS; ++i) {
		const auto idx1 = randomIndex(), idx2 = randomIndex();
		markered[idx1] = markered[idx2] = true;
		model.swap(idx1, idx2);
	}
	expectMarkers(model, markered);

	model.clearMarkers();
	auto snapshot = model.capture();
	for (std::size_t i = 0; i < model.size(); ++i) EXPECT_FALSE(snapshot->markered(i));
}
