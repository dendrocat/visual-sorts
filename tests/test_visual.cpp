#include <string>
#include <vector>

#include <gtest/gtest.h>

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderTexture.hpp>

#include <VisualType.hpp>

#include <model/ImmutableModel.hpp>
#include <model/VectorModel.hpp>

#include <visual/Statistics.hpp>
#include <visual/VectorVisualizer.hpp>
#include <visual/VisualizerFactory.hpp>

#if defined(__SANITIZE_ADDRESS__)
#define VISUAL_TEST_ASAN 1
#elif defined(__has_feature)
#if __has_feature(address_sanitizer)
#define VISUAL_TEST_ASAN 1
#endif
#endif

#ifndef VISUAL_TEST_ASAN
#define VISUAL_TEST_ASAN 0
#endif

namespace
{

bool renderingAvailable() { return VISUAL_TEST_ASAN == 0; }

bool createRenderTexture(sf::RenderTexture& texture) {
	return texture.resize({ 640, 480 });
}

} // namespace

TEST(VisualFactoryTest, ReturnsNullForUnsupportedVisualizer) {
	const auto& factory = VisualizerFactory::instance();
	VectorModel model{ 10 };

	auto visualizer = factory.create(static_cast<visual::VisualType>(999), model.size());
	EXPECT_EQ(visualizer, nullptr);
}

TEST(StatisticsTest, UpdatesFromModelWithoutCrashing) {
	if (!renderingAvailable()) {
		GTEST_SKIP() << "Skipping OpenGL rendering under ASan (driver leaks)";
	}

	VectorModel model{ 10 };
	Statistics  statistics{ model.size() };

	statistics.setSort("Bubble Sort");
	statistics.setSize(20);
	statistics.setPosition({ 10.f, 10.f });

	(void)model.compare(1, 2);
	model.set(0, 42);
	model.swap(1, 2);

	auto snapshot = model.capture();
	statistics.update(*snapshot);

	sf::RenderTexture texture;
	if (!createRenderTexture(texture)) GTEST_SKIP() << "No OpenGL context available";

	texture.clear(sf::Color::Black);
	texture.draw(statistics);
	texture.display();
}

struct VisualCase {
	visual::VisualType type;
	std::string        name;
};

std::vector<VisualCase> collectVisuals() {
	std::vector<VisualCase> visuals{
#define X(name) { visual::VisualType::name, #name },
		VISUAL_TYPES(X)
#undef X
	};
	return visuals;
}

class VisualTest : public ::testing::TestWithParam<VisualCase> { };

INSTANTIATE_TEST_SUITE_P(Visual, VisualTest, ::testing::ValuesIn(collectVisuals()),
						 [](const auto& info) { return info.param.name; });

TEST_P(VisualTest, CanCreateSupported) {
	const auto& factory = VisualizerFactory::instance();
	VectorModel model{ 10 };

	auto visual = factory.create(GetParam().type, model.size());
	EXPECT_NE(visual, nullptr);
}

TEST_P(VisualTest, CanBeConfiguredAndDrawn) {
	if (!renderingAvailable()) {
		GTEST_SKIP() << "Skipping OpenGL rendering under ASan (driver leaks)";
	}

	sf::RenderTexture texture;
	if (!createRenderTexture(texture)) GTEST_SKIP() << "No OpenGL context available";

	VectorModel model{ 10 };

	auto visualizer = VisualizerFactory::instance().create(GetParam().type, model.size());
	ASSERT_NE(visualizer, nullptr);

	visualizer->setSize({ 600.f, 400.f });
	visualizer->setPosition({ 320.f, 240.f });

	auto snapshot = model.capture();
	visualizer->update(*snapshot);

	model.set(0, model.get(0));
	model.swap(1, 2);

	snapshot = model.capture();
	visualizer->update(*snapshot);

	texture.clear(sf::Color::Black);
	texture.draw(*visualizer);
	texture.display();
}
