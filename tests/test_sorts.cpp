#include <iostream>

#include "model/VectorModel.hpp"
#include "sorts/AlgorithmFactory.hpp"
#include "sorts/SortingAlgorithm.hpp"

using namespace sorts;

bool isSorted(const VectorModel& model) {
	for (std::size_t i = 0; i < model.size(); ++i)
		if (model.get(i) != static_cast<int>(i)) return false;
	return true;
}

bool runCase(SortingAlgorithm& sorter, std::size_t size, const std::string_view& desc) {
	VectorModel model{ size };

	auto s = sorts::AlgorithmFactory::instance().shuffler();

	s->sort(model);
	sorter.sort(model);

	if (isSorted(model)) {
		std::cout << "PASSED: " << desc << "\n";
		return true;
	}

	std::cerr << "FAILED: " << desc << ", size = " << size << "\n  got: ";
	for (std::size_t i = 0; i < model.size(); ++i) std::cerr << model.get(i) << ' ';
	std::cerr << '\n';
	return false;
}

int testOne(sorts::SortingAlgorithm& sorter) {
	int failures = 0;

	auto name = sorter.info().name;
	std::cout << name << " testing...\n";
	for (const auto size : { 2, 4, 5, 6, 10, 512, 1000 }) {
		std::string desc = std::to_string(size) + " elements";
		if (!runCase(sorter, size, desc)) {
			++failures;
			break;
		}
	}

	if (failures == 0) {
		std::cout << name << ": All tests passed\n";
		return 0;
	}

	std::cerr << name << ": " << failures << " test(s) failed\n";
	return 1;
}

int main() {
	std::size_t passed = 0, failed = 0;
	while (auto sorter = sorts::AlgorithmFactory::instance().next()) {
		int res = testOne(*sorter);
		passed += 1 - res;
		failed += res;
	}
	std::cout << passed << " passed, " << failed << " failed\n";
	if (failed > 0) return 1;
	return 0;
}
