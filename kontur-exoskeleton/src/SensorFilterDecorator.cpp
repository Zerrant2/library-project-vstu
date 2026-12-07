#include "SensorFilterDecorator.h"
#include <algorithm>
#include <iomanip>
#include <stdexcept>

namespace kontur {

SensorFilterDecorator::SensorFilterDecorator(std::shared_ptr<Sensor> wrapped)
    : Sensor(wrapped ? wrapped->getId() : "INVALID", wrapped ? wrapped->getUnit() : "u"),
      wrapped_(std::move(wrapped)) {
    if (!wrapped_) {
        throw std::invalid_argument("Декоратор фильтра не может оборачивать пустой указатель");
    }
}

void SensorFilterDecorator::display(std::ostream& os) const {
    wrapped_->display(os);
}

LowPassFilterDecorator::LowPassFilterDecorator(std::shared_ptr<Sensor> wrapped, double alpha)
    : SensorFilterDecorator(std::move(wrapped)), alpha_(alpha), initialized_(false), filtered_(0.0) {
    if (alpha_ <= 0.0 || alpha_ > 1.0) {
        throw std::invalid_argument("Коэффициент ФНЧ alpha должен быть в диапазоне (0.0; 1.0]");
    }
}

double LowPassFilterDecorator::readValue(double cyclePhase) {
    double raw = wrapped_->readValue(cyclePhase);
    if (!initialized_) {
        filtered_ = raw;
        initialized_ = true;
    } else {
        filtered_ = alpha_ * raw + (1.0 - alpha_) * filtered_;
    }
    lastValue_ = filtered_;
    return filtered_;
}

void LowPassFilterDecorator::display(std::ostream& os) const {
    os << "[ФНЧ alpha=" << std::fixed << std::setprecision(2) << alpha_ << "] ";
    wrapped_->display(os);
}

SpikeClampDecorator::SpikeClampDecorator(std::shared_ptr<Sensor> wrapped, double maxStepDelta)
    : SensorFilterDecorator(std::move(wrapped)), maxStepDelta_(maxStepDelta), initialized_(false), prevOutput_(0.0) {
    if (maxStepDelta_ <= 0.0) {
        throw std::invalid_argument("Максимальный допустимый скачок фильтра должен быть положительным");
    }
}

double SpikeClampDecorator::readValue(double cyclePhase) {
    double raw = wrapped_->readValue(cyclePhase);
    if (!initialized_) {
        prevOutput_ = raw;
        initialized_ = true;
    } else {
        double delta = std::clamp(raw - prevOutput_, -maxStepDelta_, maxStepDelta_);
        prevOutput_ += delta;
    }
    lastValue_ = prevOutput_;
    return prevOutput_;
}

void SpikeClampDecorator::display(std::ostream& os) const {
    os << "[Антивыброс dMax=" << std::fixed << std::setprecision(1) << maxStepDelta_ << "] ";
    wrapped_->display(os);
}

CalibrationOffsetDecorator::CalibrationOffsetDecorator(std::shared_ptr<Sensor> wrapped, double offset)
    : SensorFilterDecorator(std::move(wrapped)), offset_(offset) {}

double CalibrationOffsetDecorator::readValue(double cyclePhase) {
    double raw = wrapped_->readValue(cyclePhase);
    lastValue_ = raw + offset_;
    return lastValue_;
}

void CalibrationOffsetDecorator::display(std::ostream& os) const {
    os << "[Калибровка " << (offset_ >= 0.0 ? "+" : "") << std::fixed << std::setprecision(2)
       << offset_ << "] ";
    wrapped_->display(os);
}

std::shared_ptr<Sensor> unwrapSensor(std::shared_ptr<Sensor> sensor) {
    while (auto dec = std::dynamic_pointer_cast<SensorFilterDecorator>(sensor)) {
        sensor = dec->getWrapped();
    }
    return sensor;
}

} // namespace kontur
