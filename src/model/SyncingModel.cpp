#include <model/SyncingModel.hpp>

SyncingModel::SyncingModel(const std::size_t size, const std::size_t gateSteps)
	: VectorModel(size), _gate(gateSteps), _snapshot(size) { }

bool SyncingModel::compare(const int& a, const int& b) {
	_gate.check();
	std::lock_guard lk{ _dataMutex };
	return VectorModel::compare(a, b);
}

void SyncingModel::set(std::size_t i, int value) {
	_gate.check();
	std::lock_guard lk{ _dataMutex };
	VectorModel::set(i, value);
}

void SyncingModel::swap(std::size_t i, std::size_t j) {
	_gate.check();
	std::lock_guard lk{ _dataMutex };
	VectorModel::swap(i, j);
}

void SyncingModel::clearMarkers() {
	std::lock_guard lk{ _dataMutex };
	VectorModel::clearMarkers();
}
void SyncingModel::resetMeasures() {
	std::lock_guard lk{ _dataMutex };
	VectorModel::resetMeasures();
}

void SyncingModel::setStopToken(std::stop_token stoken) noexcept {
	_gate.setStopToken(stoken);
}

void SyncingModel::lock() { _gate.lock(); }
void SyncingModel::unlock() { _gate.unlock(); }

const VectorModel& SyncingModel::snapshot() const { return _snapshot; }
void               SyncingModel::updateSnapshot() {
	std::lock_guard lk{ _dataMutex };
	VectorModel::copyTo(_snapshot);
	VectorModel::clearMarkers();
}
