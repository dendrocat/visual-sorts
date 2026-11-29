#pragma once

#include <functional>
#include <memory>

#include <macroses.hpp>

#include <Complexity.hpp>

#include "SortingAlgorithm.hpp"

namespace sorts
{

class AlgorithmFactory {
  private:
	using Creator = std::function<std::unique_ptr<SortingAlgorithm>()>;
	struct Entry {
		Complexity complexity;
		Creator    creator;
	};
	std::vector<Entry> _registry;

	std::size_t _curIdx;
	Complexity  _complexity;

	void init();
	AlgorithmFactory();

  public:
	NO_COPY_MOVE(AlgorithmFactory);

	static AlgorithmFactory& instance();

	void filter(Complexity complexity);
	void resetFilter();

	std::unique_ptr<SortingAlgorithm> shuffler();

	std::unique_ptr<SortingAlgorithm> create(std::size_t index);

	std::unique_ptr<SortingAlgorithm> next();

	void resetIndex();
};

}; // namespace sorts
