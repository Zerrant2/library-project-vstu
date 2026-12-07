#include "Sensor.h"
#include <algorithm>
#include <cmath>
#include <iomanip>

namespace kontur {

namespace {
constexpr double kPi = 3.14159265358979323846;

double wrapPhase(double p) {
    if (p < 0.0 || p > 1.0) {
        throw std::invalid_argument("Фаза цикла шага должна находиться в диапазоне [0.0; 1.0]");
    }
    return p;
}
} // namespace

Sensor::Sensor(const std::string& id, const std::string& unit)
    : id_(id), unit_(unit), healthy_(true), lastValue_(0.0) {
    if (id_.empty()) {
        throw std::invalid_argument("Идентификатор датчика не может быть пустым");
    }
    if (unit_.empty()) {
        throw std::invalid_argument("Единица измерения датчика не может быть пустой");
    }
}

ImuSensor::ImuSensor(const std::string& id, double amplitudeDeg, double noiseOffsetDeg)
    : Sensor(id, "deg"), amplitudeDeg_(amplitudeDeg), noiseOffsetDeg_(noiseOffsetDeg) {
    if (amplitudeDeg_ <= 0.0 || amplitudeDeg_ > 60.0) {
        throw std::invalid_argument("Амплитуда угла IMU должна быть в диапазоне (0; 60] град");
    }
}

double ImuSensor::readValue(double cyclePhase) {
    double p = wrapPhase(cyclePhase);
    if (!healthy_) {
        throw std::runtime_error("Отказ датчика IMU: " + id_);
    }
    double deg = amplitudeDeg_ * std::cos(2.0 * kPi * p) + 3.5 * std::sin(4.0 * kPi * p) + 3.0 + noiseOffsetDeg_;
    lastValue_ = deg;
    return deg;
}

void ImuSensor::display(std::ostream& os) const {
    os << "[IMU] " << id_ << " | Последнее значение: " << std::fixed << std::setprecision(2)
       << lastValue_ << " " << unit_ << " | Статус: " << (healthy_ ? "OK" : "ОТКАЗ") << "\n";
}

JointEncoderSensor::JointEncoderSensor(const std::string& id, double maxFlexionDeg)
    : Sensor(id, "deg"), maxFlexionDeg_(maxFlexionDeg), lastVelocityDegPerSec_(0.0) {
    if (maxFlexionDeg_ <= 0.0 || maxFlexionDeg_ > 90.0) {
        throw std::invalid_argument("Максимальное сгибание колена должно быть в диапазоне (0; 90] град");
    }
}

double JointEncoderSensor::readValue(double cyclePhase) {
    double p = wrapPhase(cyclePhase);
    if (!healthy_) {
        throw std::runtime_error("Отказ энкодера сустава: " + id_);
    }
    double loadingPeak = 14.0 * std::exp(-std::pow((p - 0.14) / 0.08, 2.0));
    double swingPeak = maxFlexionDeg_ * std::exp(-std::pow((p - 0.72) / 0.13, 2.0));
    double deg = 4.0 + loadingPeak + swingPeak;

    double dLoading = loadingPeak * (-2.0 * (p - 0.14) / (0.08 * 0.08));
    double dSwing = swingPeak * (-2.0 * (p - 0.72) / (0.13 * 0.13));
    lastVelocityDegPerSec_ = (dLoading + dSwing) / 1.2;
    lastValue_ = deg;
    return deg;
}

void JointEncoderSensor::display(std::ostream& os) const {
    os << "[Энкодер] " << id_ << " | Угол: " << std::fixed << std::setprecision(2)
       << lastValue_ << " " << unit_ << " | Скорость: " << lastVelocityDegPerSec_
       << " deg/s | Статус: " << (healthy_ ? "OK" : "ОТКАЗ") << "\n";
}

FootForceSensor::FootForceSensor(const std::string& id, double bodyWeightFactor)
    : Sensor(id, "BW"), bodyWeightFactor_(bodyWeightFactor) {
    if (bodyWeightFactor_ <= 0.0 || bodyWeightFactor_ > 2.0) {
        throw std::invalid_argument("Коэффициент нагрузки стопы должен быть в диапазоне (0; 2.0]");
    }
}

double FootForceSensor::readValue(double cyclePhase) {
    double p = wrapPhase(cyclePhase);
    if (!healthy_) {
        throw std::runtime_error("Отказ датчика нагрузки стопы: " + id_);
    }
    double load = 0.02;
    if (p < 0.15) {
        load = 0.20 + 0.72 * (p / 0.15);
    } else if (p < 0.50) {
        load = 0.92 + 0.06 * std::sin(kPi * (p - 0.15) / 0.35);
    } else if (p < 0.62) {
        load = 0.92 * (1.0 - (p - 0.50) / 0.12);
    } else {
        load = 0.02;
    }
    lastValue_ = std::clamp(load * bodyWeightFactor_, 0.0, 1.5);
    return lastValue_;
}

void FootForceSensor::display(std::ostream& os) const {
    os << "[Датчик стопы] " << id_ << " | Нагрузка: " << std::fixed << std::setprecision(2)
       << lastValue_ << " " << unit_ << " | Статус: " << (healthy_ ? "OK" : "ОТКАЗ") << "\n";
}

EmgSensor::EmgSensor(const std::string& id, double baseActivation)
    : Sensor(id, "norm"), baseActivation_(baseActivation) {
    if (baseActivation_ < 0.0 || baseActivation_ > 1.0) {
        throw std::invalid_argument("Базовый уровень ЭМГ должен быть в диапазоне [0.0; 1.0]");
    }
}

double EmgSensor::readValue(double cyclePhase) {
    double p = wrapPhase(cyclePhase);
    if (!healthy_) {
        throw std::runtime_error("Отказ датчика ЭМГ: " + id_);
    }
    // Поверхностная ЭМГ четырёхглавой мышцы: всплески при принятии нагрузки и подготовке переноса
    double burst1 = 0.35 * std::exp(-std::pow((p - 0.10) / 0.09, 2.0));
    double burst2 = 0.45 * std::exp(-std::pow((p - 0.58) / 0.10, 2.0));
    lastValue_ = std::clamp(0.15 + baseActivation_ * (burst1 + burst2), 0.0, 1.0);
    return lastValue_;
}

void EmgSensor::display(std::ostream& os) const {
    os << "[ЭМГ] " << id_ << " | Активность мышц: " << std::fixed << std::setprecision(2)
       << lastValue_ << " " << unit_ << " | Статус: " << (healthy_ ? "OK" : "ОТКАЗ") << "\n";
}

} // namespace kontur
