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

std::size_t VectorModel::compares() const { return _compares; }
std::size_t VectorModel::sets() const { return _sets; }
std::size_t VectorModel::swaps() const { return _swaps; }

void VectorModel::resetMeasures() { _compares = _sets = _swaps = 0; }

bool VectorModel::markered(std::size_t i) const { return _markers[i]; }

void VectorModel::clearMarkers() { std::ranges::fill(_markers, false); }

void VectorModel::copyTo(VectorModel& other) const {
	if (other.size() != this->size()) {
		other._container.resize(this->size());
		other._markers.resize(this->size());
	}
	std::copy(this->_container.begin(), this->_container.end(), other._container.begin());
	std::copy(this->_markers.begin(), this->_markers.end(), other._markers.begin());

	other._compares = this->_compares;
	other._sets = this->_sets;
	other._swaps = this->_swaps;
}
