#include <model/SyncingModel.hpp>

SyncingModel::SyncingModel(std::size_t size, std::size_t gateSteps)
	: _gate(gateSteps), _model(size) { }

std::size_t SyncingModel::size() const noexcept { return _model.size(); }

int SyncingModel::get(std::size_t i) const {
	std::lock_guard lk{ _dataMutex };
	return _model.get(i);
}

bool SyncingModel::compare(const int& a, const int& b) {
	_gate.check();
	std::lock_guard lk{ _dataMutex };
	return _model.compare(a, b);
}

void SyncingModel::set(std::size_t i, int value) {
	_gate.check();
	std::lock_guard lk{ _dataMutex };
	_model.set(i, value);
}

void SyncingModel::swap(std::size_t i, std::size_t j) {
	_gate.check();
	std::lock_guard lk{ _dataMutex };
	_model.swap(i, j);
}

void SyncingModel::clearMarkers() {
	std::lock_guard lk{ _dataMutex };
	_model.clearMarkers();
}
void SyncingModel::resetMeasures() {
	std::lock_guard lk{ _dataMutex };
	_model.resetMeasures();
}

std::unique_ptr<ImmutableModel> SyncingModel::capture() const {
	std::lock_guard lk{ *this };
	auto snapshot = _model.capture();
	return snapshot;
}

void SyncingModel::setStopToken(std::stop_token stoken) noexcept {
	_gate.setStopToken(stoken);
}

void SyncingModel::lock() const {
	_dataMutex.lock();
	if (_lockDepth++ == 0) _gate.lock();
}

void SyncingModel::unlock() const {
	if (--_lockDepth == 0) _gate.unlock();
	_dataMutex.unlock();
}
