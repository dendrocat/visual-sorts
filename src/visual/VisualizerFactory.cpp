#include <visual/VisualizerFactory.hpp>

#include "Bar.hpp"
#include "Ellipse.hpp"

VisualizerFactory::VisualizerFactory() { init(); }

void VisualizerFactory::addVisual(visual::VisualType type, Creator creator) {
	_registry.emplace(type, std::move(creator));
}

#define ADD_VISUAL(name, type)          \
	addVisual(visual::VisualType::name, \
			  [](std::size_t count) { return std::make_unique<type>(count); })

void VisualizerFactory::init() {
	ADD_VISUAL(Bar, Bar);
	ADD_VISUAL(Ellipse, Ellipse);
}

#undef ADD_VISUAL

const VisualizerFactory& VisualizerFactory::instance() {
	static VisualizerFactory factory;
	return factory;
}

std::unique_ptr<VectorVisualizer> VisualizerFactory::create(visual::VisualType type,
															std::size_t count) const {
	if (!_registry.contains(type)) return nullptr;
	return _registry.at(type)(count);
}
