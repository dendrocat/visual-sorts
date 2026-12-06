#include <model/VectorModel.hpp>

#include <algorithm>
#include <numeric>
#include <utility>

VectorModel::VectorModel(std::size_t size)
	: _container(size), _markers(size, false), _compares(0), _sets(0), _swaps(0) {
	std::ranges::iota(_container, 0);
}

std::size_t VectorModel::size() const noexcept { return _container.size(); }

int VectorModel::get(std::size_t i) const { return _container[i]; }

bool VectorModel::compare(const int& a, const int& b) {
	++_compares;
	return a < b;
}

void VectorModel::set(std::size_t i, int val) {
	_markers[i] = true;
	_container[i] = val;
	++_sets;
}

void VectorModel::swap(std::size_t i, std::size_t j) {
	_markers[i] = _markers[j] = true;
	std::swap(_container[i], _container[j]);
	++_swaps;
}

void VectorModel::resetMeasures() { _compares = _sets = _swaps = 0; }

void VectorModel::clearMarkers() { std::ranges::fill(_markers, false); }

std::size_t VectorModel::compares() const noexcept { return _compares; }
std::size_t VectorModel::sets() const noexcept { return _sets; }
std::size_t VectorModel::swaps() const noexcept { return _swaps; }

bool VectorModel::markered(std::size_t i) const { return _markers[i]; }
