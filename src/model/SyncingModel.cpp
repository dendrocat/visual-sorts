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

void SyncingModel::setStopToken(std::stop_token stoken) noexcept {
	_gate.setStopToken(stoken);
}

void SyncingModel::lock() {
	_dataMutex.lock();
	if (_lockDepth++ == 0) _gate.lock();
}

void SyncingModel::unlock() {
	if (--_lockDepth == 0) _gate.unlock();
	_dataMutex.unlock();
}

SyncingModel::Locked::Locked(SyncingModel& model) : _sm(model) { _sm.lock(); }
SyncingModel::Locked::~Locked() { _sm.unlock(); }

std::size_t SyncingModel::Locked::size() const noexcept { return _sm._model.size(); }

int SyncingModel::Locked::get(std::size_t i) const { return _sm._model.get(i); }

bool SyncingModel::Locked::markered(std::size_t i) const {
	return _sm._model.markered(i);
}

std::size_t SyncingModel::Locked::compares() const noexcept {
	return _sm._model.compares();
}
std::size_t SyncingModel::Locked::sets() const noexcept { return _sm._model.sets(); }
std::size_t SyncingModel::Locked::swaps() const noexcept { return _sm._model.swaps(); }
