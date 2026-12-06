#include <cstddef>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include <gtest/gtest.h>

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderTexture.hpp>

#include <Complexity.hpp>
#include <VisualType.hpp>

#include <args/Options.hpp>

#include <model/SyncingModel.hpp>
#include <model/VectorModel.hpp>

#include <sorts/AlgorithmFactory.hpp>

#include <app/App.hpp>
#include <app/Scene.hpp>
#include <app/SortingManager.hpp>

#if defined(__SANITIZE_ADDRESS__)
#define APP_TEST_ASAN 1
#elif defined(__has_feature)
#if __has_feature(address_sanitizer)
#define APP_TEST_ASAN 1
#endif
#endif

#ifndef APP_TEST_ASAN
#define APP_TEST_ASAN 0
#endif

namespace
{

constexpr std::size_t SIZE = 32;
constexpr std::size_t GATE = 1000;

bool renderingAvailable() { return APP_TEST_ASAN == 0; }

bool createRenderTexture(sf::RenderTexture& texture) {
	return texture.resize({ 640, 480 });
}

std::shared_ptr<const std::string> waitForAlgorithmName(SortingManager& manager) {
	using namespace std::chrono_literals;

	for (int attempt = 0; attempt < 400; ++attempt) {
		auto name = manager.algorithmName();
		if (name) return name;
		std::this_thread::sleep_for(5ms);
	}
	return nullptr;
}

struct VisualCase {
	visual::VisualType type;
	std::string        name;
};

std::vector<VisualCase> collectVisuals() {
	return {
#define X(name) { visual::VisualType::name, #name },
		VISUAL_TYPES(X)
#undef X
	};
}

class AppModuleFixture : public ::testing::Test {
  protected:
	void SetUp() override {
		sorts::AlgorithmFactory::instance().resetFilter();
		sorts::AlgorithmFactory::instance().resetIndex();
	}

	void TearDown() override {
		sorts::AlgorithmFactory::instance().resetFilter();
		sorts::AlgorithmFactory::instance().resetIndex();
	}
};

class AppTest : public AppModuleFixture { };

class SceneVisualTest : public AppModuleFixture,
						public ::testing::WithParamInterface<VisualCase> { };

class SortingManagerTest : public AppModuleFixture { };

INSTANTIATE_TEST_SUITE_P(, SceneVisualTest, ::testing::ValuesIn(collectVisuals()),
						 [](const auto& info) { return info.param.name; });

TEST_P(SceneVisualTest, DefaultApplication) {
	Scene scene{ SIZE, GetParam().type };

	EXPECT_NO_THROW(scene.setSize({ 800, 600 }));
	EXPECT_NO_THROW(scene.setAlgorithmName("Bubble Sort"));

	VectorModel model{ SIZE };
	(void)model.compare(0, 1);
	model.set(0, static_cast<int>(SIZE - 1));
	model.swap(1, 2);

	EXPECT_NO_THROW(scene.update(model));
}

TEST_P(SceneVisualTest, CanBeDrawn) {
	if (!renderingAvailable()) {
		GTEST_SKIP() << "Skipping OpenGL rendering under ASan (driver leaks)";
	}

	sf::RenderTexture texture;
	if (!createRenderTexture(texture)) GTEST_SKIP() << "No OpenGL context available";

	Scene scene{ SIZE, GetParam().type };
	scene.setSize({ 640, 480 });
	scene.setAlgorithmName("Quick Sort");

	VectorModel model{ SIZE };
	for (std::size_t i = 0; i < SIZE; ++i) model.set(i, static_cast<int>(i));

	scene.update(model);

	texture.clear(sf::Color::Black);
	texture.draw(scene);
	texture.display();
}

TEST_F(SortingManagerTest, AppliesComplexityFilter) {
	SyncingModel   model{ SIZE, GATE };
	SortingManager manager{ model, sorts::Complexity::Linear };

	auto& factory = sorts::AlgorithmFactory::instance();
	factory.resetIndex();

	std::size_t algorithms = 0;
	while (auto algorithm = factory.next()) {
		EXPECT_NE(algorithm->info().complexity & sorts::Complexity::Linear,
				  sorts::Complexity::None);
		++algorithms;
	}
	EXPECT_GT(algorithms, 0u);
}

TEST_F(SortingManagerTest, StartsWithoutAlgorithm) {
	SyncingModel   model{ SIZE, GATE };
	SortingManager manager{ model, sorts::Complexity::Linear };

	EXPECT_EQ(manager.algorithmName(), nullptr);
}

TEST_F(SortingManagerTest, PublishesShufflerNameAfterStart) {
	SyncingModel   model{ SIZE, GATE };
	SortingManager manager{ model, sorts::Complexity::Linear };

	const std::string expected{
		sorts::AlgorithmFactory::instance().shuffler()->info().name
	};

	manager.start();

	auto name = waitForAlgorithmName(manager);
	ASSERT_NE(name, nullptr);
	EXPECT_EQ(*name, expected);

	manager.stop();

	EXPECT_NE(manager.algorithmName(), nullptr);
}

TEST_F(SortingManagerTest, StartIsIdempotent) {
	SyncingModel   model{ SIZE, GATE };
	SortingManager manager{ model, sorts::Complexity::Linear };

	manager.start();
	auto first = waitForAlgorithmName(manager);
	ASSERT_NE(first, nullptr);

	EXPECT_NO_THROW(manager.start());

	auto second = manager.algorithmName();
	ASSERT_NE(second, nullptr);
	EXPECT_EQ(*first, *second);

	manager.stop();
}

TEST_F(SortingManagerTest, StopIsIdempotent) {
	SyncingModel   model{ SIZE, GATE };
	SortingManager manager{ model, sorts::Complexity::Linear };

	EXPECT_NO_THROW(manager.stop());
	EXPECT_NO_THROW(manager.stop());

	manager.start();
	ASSERT_NE(waitForAlgorithmName(manager), nullptr);

	EXPECT_NO_THROW(manager.stop());
	EXPECT_NO_THROW(manager.stop());
}

TEST_F(SortingManagerTest, StopsInDestructor) {
	SyncingModel model{ SIZE, GATE };

	{
		SortingManager manager{ model, sorts::Complexity::Linear };
		manager.start();
		ASSERT_NE(waitForAlgorithmName(manager), nullptr);
	}

	SUCCEED();
}

TEST_F(SortingManagerTest, KeepsNameAlive) {
	SyncingModel   model{ SIZE, GATE };
	SortingManager manager{ model, sorts::Complexity::Linear };

	manager.start();
	auto name = waitForAlgorithmName(manager);
	ASSERT_NE(name, nullptr);

	const std::string expected = *name;
	manager.stop();

	EXPECT_EQ(*name, expected);
}

TEST_F(SortingManagerTest, CanUpdateSceneWhileSorting) {
	SyncingModel   model{ SIZE, GATE };
	SortingManager manager{ model, sorts::Complexity::Linear };
	Scene          scene{ SIZE, visual::VisualType::Bar };

	scene.setSize({ 640, 480 });
	manager.start();

	auto name = waitForAlgorithmName(manager);
	ASSERT_NE(name, nullptr);
	scene.setAlgorithmName(*name);

	{
		SyncingModel::Locked locked{ model };
		EXPECT_NO_THROW(scene.update(locked));
		EXPECT_NO_THROW(model.clearMarkers());
	}

	manager.stop();
}

TEST_F(AppTest, CanBeConstructed) {
	Options options;
	options.vectorSize = 10;
	options.gateSteps = 1;
	options.type = visual::VisualType::Ellipse;
	options.complexity = sorts::Complexity::NLogN;

	EXPECT_NO_THROW({ App app{ options }; });
}

TEST_F(AppTest, CanBeConstructedForEveryVisualType) {
	for (const auto& visual : collectVisuals()) {
		Options options;
		options.vectorSize = SIZE;
		options.gateSteps = GATE;
		options.type = visual.type;

		EXPECT_NO_THROW({ App app{ options }; }) << visual.name;
	}
}

}; // namespace
