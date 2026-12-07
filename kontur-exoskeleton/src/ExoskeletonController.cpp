#include "ExoskeletonController.h"
#include "SensorFilterDecorator.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <stdexcept>

namespace kontur {

namespace {
constexpr double kDegToRad = 3.14159265358979323846 / 180.0;
} // namespace

ExoskeletonController::ExoskeletonController()
    : classifier_(3),
      safety_(),
      strategy_(std::make_unique<LevelWalkingStrategy>()),
      thighLengthM_(0.43),
      shankLengthM_(0.41) {}

ExoskeletonController& ExoskeletonController::getInstance() {
    static ExoskeletonController instance;
    return instance;
}

void ExoskeletonController::configureLinkLengths(double thighLengthM, double shankLengthM) {
    if (thighLengthM <= 0.1 || shankLengthM <= 0.1) {
        throw std::invalid_argument("Длины звеньев экзоскелета должны быть больше 0.1 м");
    }
    thighLengthM_ = thighLengthM;
    shankLengthM_ = shankLengthM;
}

void ExoskeletonController::setMotionStrategy(std::unique_ptr<MotionStrategy> strategy) {
    if (!strategy) {
        throw std::invalid_argument("Стратегия управления движением не может быть пустой");
    }
    strategy_ = std::move(strategy);
}

std::string ExoskeletonController::getMotionStrategyName() const {
    return strategy_ ? strategy_->getName() : "None";
}

void ExoskeletonController::addSensor(std::shared_ptr<Sensor> sensor) {
    if (!sensor) {
        throw std::invalid_argument("Нельзя добавить пустой указатель на датчик");
    }
    sensors_.push_back(std::move(sensor));
}

void ExoskeletonController::computeForwardKinematics(double hipDeg, double kneeDeg,
                                                     double& footX_m, double& footY_m) const {
    double th = hipDeg * kDegToRad;
    double tk = kneeDeg * kDegToRad;
    footX_m = thighLengthM_ * std::sin(th) + shankLengthM_ * std::sin(th - tk);
    footY_m = -(thighLengthM_ * std::cos(th) + shankLengthM_ * std::cos(th - tk));
}

std::vector<TelemetryFrame> ExoskeletonController::runGaitCycle(int frames, double cycleDurationSec) {
    if (frames <= 0) {
        throw std::invalid_argument("Количество кадров симуляции должно быть положительным");
    }
    if (cycleDurationSec <= 0.0) {
        throw std::invalid_argument("Длительность цикла шага должна быть положительной");
    }
    if (sensors_.empty()) {
        throw std::runtime_error("К контроллеру не подключено ни одного датчика");
    }

    history_.clear();
    history_.reserve(static_cast<std::size_t>(frames));

    for (int i = 0; i < frames; ++i) {
        double phase = static_cast<double>(i) / static_cast<double>(frames);
        TelemetryFrame frame;
        frame.stepIndex = i;
        frame.timeSec = phase * cycleDurationSec;

        for (const auto& s : sensors_) {
            double val = s->readValue(phase);
            std::string type = s->getType();
            if (type == "IMU") {
                frame.hipDeg = val;
            } else if (type == "JointEncoder") {
                frame.kneeDeg = val;
                auto raw = unwrapSensor(s);
                if (auto enc = std::dynamic_pointer_cast<JointEncoderSensor>(raw)) {
                    frame.kneeVelDegPerSec = enc->getLastVelocity();
                }
            } else if (type == "FootForce") {
                frame.footLoad = val;
            } else if (type == "EMG") {
                frame.emgLevel = val;
            }
        }

        auto [predPhase, conf] = classifier_.classify(
            frame.hipDeg, frame.kneeDeg, frame.kneeVelDegPerSec, frame.footLoad);
        frame.predictedPhase = predPhase;
        frame.confidence = conf;

        strategy_->computeControl(phase, frame,
                                  frame.targetHipDeg, frame.targetKneeDeg,
                                  frame.hipTorqueNm, frame.kneeTorqueNm);

        computeForwardKinematics(frame.hipDeg, frame.kneeDeg, frame.footX_m, frame.footY_m);
        safety_.validateAndClamp(frame);

        history_.push_back(frame);
        if (!frame.safetyOk) {
            break;
        }
    }

    return history_;
}

void ExoskeletonController::exportCsv(const std::string& filename) const {
    if (history_.empty()) {
        throw std::runtime_error("Нет данных телеметрии для экспорта");
    }
    std::ofstream out(filename);
    if (!out.is_open()) {
        throw std::runtime_error("Не удалось открыть CSV-файл для записи: " + filename);
    }
    out << "step,time_s,hip_deg,knee_deg,knee_vel,foot_load,emg,phase,conf,target_hip,target_knee,hip_tau_nm,knee_tau_nm,foot_x_m,foot_y_m,safety\n";
    out << std::fixed << std::setprecision(4);
    for (const auto& f : history_) {
        out << f.stepIndex << "," << f.timeSec << "," << f.hipDeg << "," << f.kneeDeg << ","
            << f.kneeVelDegPerSec << "," << f.footLoad << "," << f.emgLevel << ","
            << gaitPhaseToString(f.predictedPhase) << "," << f.confidence << ","
            << f.targetHipDeg << "," << f.targetKneeDeg << ","
            << f.hipTorqueNm << "," << f.kneeTorqueNm << ","
            << f.footX_m << "," << f.footY_m << "," << (f.safetyOk ? "OK" : "SAFE_STOP") << "\n";
    }
}

void ExoskeletonController::displaySummary(std::ostream& os) const {
    os << "=== Сводка модуля «Контур-МК» (v2.0 — GoF Patterns) ===\n";
    os << "Активная стратегия движения: " << getMotionStrategyName() << "\n";
    os << "Подключено датчиков: " << sensors_.size() << "\n";
    for (const auto& s : sensors_) {
        s->display(os);
    }
    os << "Кадров телеметрии: " << history_.size() << "\n";
    os << "Статус SafetyMonitor: " << (safety_.isEmergencyStop() ? "SAFE STOP (" + safety_.getLastIncident() + ")" : "НОРМА") << "\n";
    if (!history_.empty()) {
        double maxHipTau = 0.0, maxKneeTau = 0.0, avgConf = 0.0;
        for (const auto& f : history_) {
            maxHipTau = std::max(maxHipTau, std::abs(f.hipTorqueNm));
            maxKneeTau = std::max(maxKneeTau, std::abs(f.kneeTorqueNm));
            avgConf += f.confidence;
        }
        avgConf /= static_cast<double>(history_.size());
        os << std::fixed << std::setprecision(2)
           << "Пиковый момент (бедро / колено): " << maxHipTau << " / " << maxKneeTau << " Н*м\n"
           << "Средняя достоверность k-NN: " << (avgConf * 100.0) << " %\n";
    }
}

void ExoskeletonController::reset() {
    sensors_.clear();
    history_.clear();
    safety_.resetEmergencyStop();
    strategy_ = std::make_unique<LevelWalkingStrategy>();
    thighLengthM_ = 0.43;
    shankLengthM_ = 0.41;
}

} // namespace kontur
