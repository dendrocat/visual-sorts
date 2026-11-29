#include <model/SyncingModel.hpp>

SyncingModel::SyncingModel(const std::size_t size, const std::size_t gateSteps)
	: VectorModel(size), _gate(gateSteps) { }


void SyncingModel::set(std::size_t i, int value) {
	_gate.check();
	VectorModel::set(i, value);
}

void SyncingModel::swap(std::size_t i, std::size_t j) {
	_gate.check();
	VectorModel::swap(i, j);
}

bool SyncingModel::compare(const int& a, const int& b) {
	_gate.check();
	return VectorModel::compare(a, b);
}

void SyncingModel::setStopToken(std::stop_token stoken) noexcept {
	_gate.setStopToken(stoken);
}

void SyncingModel::lock() { _gate.lock(); }
void SyncingModel::unlock() { _gate.unlock(); }
