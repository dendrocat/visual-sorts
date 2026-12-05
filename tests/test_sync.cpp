#include <atomic>
#include <chrono>
#include <cstddef>
#include <semaphore>
#include <thread>
#include <unordered_set>

#include <gtest/gtest.h>

#include <Random.hpp>

#include <SortCanceledException.hpp>

#include <model/SyncingModel.hpp>

constexpr std::size_t SIZE = 100;
constexpr std::size_t GATE = 5;

constexpr int CHECKER = -100;

void wait() { std::this_thread::sleep_for(std::chrono::milliseconds(10)); }

TEST(GateTest, CountLock) {
	std::atomic<std::size_t> cnt = 0;
	std::binary_semaphore    entered{ 0 };

	SyncGate     gate{ GATE };
	std::jthread t([&gate, &cnt, &entered]() {
		for (std::size_t i = 0; i < 2 * GATE; ++i) {
			if (i == GATE) entered.release();
			gate.check();
			cnt.fetch_add(1);
		}
	});
	entered.acquire();
	wait();
	EXPECT_EQ(cnt.load(), GATE);

	gate.unlock();
	t.join();
	EXPECT_EQ(cnt.load(), 2 * GATE);
}

TEST(GateTest, ThrowsWhenStopped) {
	SyncGate         gate{ GATE };
	std::stop_source source;
	gate.setStopToken(source.get_token());

	source.request_stop();
	EXPECT_THROW(gate.check(), SortCanceledException);
}

TEST(GateTest, StopUnblockCheck) {
	SyncGate         gate{ 1 };
	std::stop_source source;
	gate.setStopToken(source.get_token());

	gate.check();

	std::atomic<bool> canceled{ false };

	std::jthread thread{ [&gate, &canceled] {
		try {
			gate.check();
		}
		catch (const SortCanceledException&) {
			canceled.store(true);
		}
	} };
	wait();
	EXPECT_FALSE(canceled.load());

	source.request_stop();
	thread.join();

	EXPECT_TRUE(canceled.load());
}

TEST(SyncingModelTest, CountLock) {
	Random random;

	std::unordered_set<std::size_t> s;
	while (s.size() < 2 * GATE) s.insert(random.get(0ul, SIZE - 1));

	std::binary_semaphore entered{ 0 };

	SyncingModel model{ SIZE, GATE };
	std::jthread t([&model, &s, &entered]() {
		std::size_t i = 0;
		for (const std::size_t idx : s) {
			if (i++ == GATE) entered.release();
			model.set(idx, CHECKER);
		}
	});
	entered.acquire();
	wait();

	model.lock();
	auto        snapshot = model.capture();
	std::size_t cnt_changed = 0;
	for (std::size_t i = 0; i < SIZE; ++i) cnt_changed += snapshot->markered(i);
	EXPECT_EQ(cnt_changed, GATE);

	model.unlock();
	t.join();

	model.lock();
	cnt_changed = 0;
	snapshot = model.capture();
	for (std::size_t i = 0; i < SIZE; ++i) cnt_changed += snapshot->markered(i);
	EXPECT_EQ(cnt_changed, 2 * GATE);
	model.unlock();
}

TEST(SyncingModelTest, ManualLock) {
	Random random;

	std::unordered_set<std::size_t> s;
	while (s.size() < GATE) s.insert(random.get(0ul, SIZE - 1));

	SyncingModel model{ SIZE, GATE };
	model.lock();
	std::jthread t([&model, &s]() {
		for (const std::size_t idx : s) model.set(idx, CHECKER);
	});
	wait();
	
	auto snapshot = model.capture();
	for (std::size_t i = 0; i < SIZE; ++i) EXPECT_FALSE(snapshot->markered(i));

	model.unlock();
	t.join();

	model.lock();
	snapshot = model.capture();
	for (std::size_t i = 0; i < SIZE; ++i) {
		bool expected_marker = false;
		if (s.contains(i)) expected_marker = true;
		EXPECT_EQ(snapshot->markered(i), expected_marker);
	}
	model.unlock();
}

TEST(SyncingModelTest, StopTokenCanBeSetAfterConstruction) {
	SyncingModel     model{ SIZE, GATE };
	std::stop_source source;

	model.setStopToken(source.get_token());
	EXPECT_NO_THROW(model.set(0, 42));

	source.request_stop();
	EXPECT_THROW(model.set(0, 43), SortCanceledException);
}

TEST(SyncingModelTest, OperationsThrowAfterStop) {
	SyncingModel     model{ SIZE, GATE };
	std::stop_source source;
	model.setStopToken(source.get_token());

	source.request_stop();

	EXPECT_THROW((void)model.compare(1, 2), SortCanceledException);
	EXPECT_THROW(model.set(0, 42), SortCanceledException);
	EXPECT_THROW(model.swap(0, 1), SortCanceledException);
}
