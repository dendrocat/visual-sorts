#include <cstddef>
#include <thread>
#include <unordered_set>

#include <gtest/gtest.h>

#include <Random.hpp>

#include <model/SyncingModel.hpp>

constexpr std::size_t SIZE = 100;
constexpr std::size_t GATE = 5;

constexpr int CHECKER = -100;

void wait() { std::this_thread::sleep_for(std::chrono::milliseconds(50)); }

TEST(GateTest, CountLock) {
	SyncGate     gate{ GATE };
	std::atomic<std::size_t>  cnt = 0;
	std::jthread t([&gate, &cnt]() {
		auto actions = 2 * GATE;
		while (actions-- > 0) {
			gate.check();
			++cnt;
		}
	});
	wait();
	EXPECT_EQ(cnt, GATE);
	gate.unlock();
	t.join();
	EXPECT_EQ(cnt, 2 * GATE);
}

TEST(SyncingModelTest, CountLock) {
	SyncingModel model{ SIZE, GATE };
	Random       random;

	std::unordered_set<std::size_t> s;
	while (s.size() < 2 * GATE) s.insert(random.get(0ul, SIZE - 1));

	std::jthread t([&model, &s]() {
		for (const std::size_t idx : s) model.set(idx, CHECKER);
	});
	wait();
	model.lock();
	std::size_t cnt_changed = 0;
	for (std::size_t i = 0; i < SIZE; ++i) cnt_changed += model.markered(i);
	EXPECT_EQ(cnt_changed, GATE);

	model.unlock();
	t.join();
	cnt_changed = 0;
	for (std::size_t i = 0; i < SIZE; ++i) cnt_changed += model.markered(i);
	EXPECT_EQ(cnt_changed, 2 * GATE);
}

TEST(SyncingModelTest, Lock) {
	SyncingModel model{ SIZE, GATE };
	Random       random;

	std::unordered_set<std::size_t> s;
	while (s.size() < GATE) s.insert(random.get(0ul, SIZE - 1));

	model.lock();
	std::jthread t([&model, &s]() {
		for (const std::size_t idx : s) model.set(idx, CHECKER);
	});
	wait();
	for (std::size_t i = 0; i < SIZE; ++i) EXPECT_FALSE(model.markered(i));
	model.unlock();
	t.join();
	for (std::size_t i = 0; i < SIZE; ++i) {
		bool expected_marker = false;
		if (s.contains(i)) expected_marker = true;
		EXPECT_EQ(model.markered(i), expected_marker);
	}
}
