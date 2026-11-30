#include "sorts/AlgorithmFactory.hpp"

#include <memory>

#include "Shuffler.hpp"

#include "CountSort.hpp"
#include "RadixSort.hpp"

#include "BubbleSort.hpp"
#include "SelectionSort.hpp"

#include "MergeSort.hpp"
#include "QuickSortDualPivot.hpp"
#include "QuickSortHoare.hpp"
#include "QuickSortLomuto.hpp"
#include "QuickSortRandom.hpp"

using namespace sorts;

#define ENTRY_CREATOR(Algorithm)                                  \
	Entry {                                                       \
		.complexity = Algorithm{}.info().complexity,              \
		.creator = []() { return std::make_unique<Algorithm>(); } \
	}

void AlgorithmFactory::init() {
	_registry.push_back(ENTRY_CREATOR(BubbleSort));
	_registry.push_back(ENTRY_CREATOR(SelectionSort));
	_registry.push_back(ENTRY_CREATOR(MergeSort));
	_registry.push_back(ENTRY_CREATOR(QuickSortLomuto));
	_registry.push_back(ENTRY_CREATOR(QuickSortHoare));
	_registry.push_back(ENTRY_CREATOR(QuickSortRandom));
	_registry.push_back(ENTRY_CREATOR(QuickSortDualPivot));
	_registry.push_back(ENTRY_CREATOR(CountSort));
	_registry.push_back(ENTRY_CREATOR(RadixSort<2>));
	_registry.push_back(ENTRY_CREATOR(RadixSort<10>));
	_registry.push_back(ENTRY_CREATOR(RadixSort<16>));
	_registry.push_back(ENTRY_CREATOR(RadixSort<256>));
};

#undef ENTRY_CREATOR

AlgorithmFactory::AlgorithmFactory() : _curIdx(0), _complexity(Complexity::All) {
	init();
}

AlgorithmFactory& AlgorithmFactory::instance() {
	static AlgorithmFactory factory;
	return factory;
}

void AlgorithmFactory::filter(Complexity complexity) { _complexity = complexity; }
void AlgorithmFactory::resetFilter() { _complexity = Complexity::All; }

std::unique_ptr<SortingAlgorithm> AlgorithmFactory::shuffler() {
	return std::make_unique<Shuffler>();
}

std::unique_ptr<SortingAlgorithm> AlgorithmFactory::create(std::size_t index) {
	if (index >= _registry.size()) return nullptr;
	return _registry[index].creator();
}

std::unique_ptr<SortingAlgorithm> AlgorithmFactory::next() {
	while (_curIdx < _registry.size() &&
		   (_registry[_curIdx].complexity & _complexity) == Complexity::None)
		++_curIdx;
	if (_curIdx >= _registry.size()) return nullptr;
	auto res = _registry[_curIdx++].creator();
	return res;
}
void AlgorithmFactory::resetIndex() { _curIdx = 0; }
