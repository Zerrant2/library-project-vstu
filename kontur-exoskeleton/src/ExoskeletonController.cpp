#include "ExoskeletonController.h"
#include <cmath>
#include <fstream>
#include <iomanip>
#include <stdexcept>

namespace kontur {

namespace {
constexpr double kDegToRad = 3.14159265358979323846 / 180.0;
constexpr double kPi = 3.14159265358979323846;
} // namespace

ExoskeletonController::ExoskeletonController(double thighLengthM, double shankLengthM)
    : classifier_(3), safety_(), thighLengthM_(thighLengthM), shankLengthM_(shankLengthM) {
    if (thighLengthM_ <= 0.1 || shankLengthM_ <= 0.1) {
        throw std::invalid_argument("Длины звеньев экзоскелета должны быть больше 0.1 м");
    }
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

        double hipDeg = 0.0;
        double kneeDeg = 0.0;
        double kneeVel = 0.0;
        double footLoad = 0.0;

        for (const auto& s : sensors_) {
            double val = s->readValue(phase);
            if (s->getType() == "IMU") {
                hipDeg = val;
            } else if (s->getType() == "JointEncoder") {
                kneeDeg = val;
                if (auto enc = std::dynamic_pointer_cast<JointEncoderSensor>(s)) {
                    kneeVel = enc->getLastVelocity();
                }
            } else if (s->getType() == "FootForce") {
                footLoad = val;
            }
        }

        frame.hipDeg = hipDeg;
        frame.kneeDeg = kneeDeg;
        frame.kneeVelDegPerSec = kneeVel;
        frame.footLoad = footLoad;

        auto [predPhase, conf] = classifier_.classify(hipDeg, kneeDeg, kneeVel, footLoad);
        frame.predictedPhase = predPhase;
        frame.confidence = conf;

        // Жёстко зашитая базовая траектория ровной ходьбы (кандидат на рефакторинг Strategy)
        frame.targetHipDeg = 18.0 * std::cos(2.0 * kPi * phase) + 3.5 * std::sin(4.0 * kPi * phase) + 3.0;
        frame.targetKneeDeg = 4.0
            + 14.0 * std::exp(-std::pow((phase - 0.14) / 0.08, 2.0))
            + 58.0 * std::exp(-std::pow((phase - 0.72) / 0.13, 2.0));

        // Импедансно-гравитационный закон управления моментом
        double kpHip = 1.6, kpKnee = 1.3, kdKnee = 0.06;
        double gravHip = 14.5 * std::sin(hipDeg * kDegToRad);
        double gravKnee = 6.2 * std::sin((hipDeg - kneeDeg) * kDegToRad);
        frame.hipTorqueNm = kpHip * (frame.targetHipDeg - hipDeg) + gravHip;
        frame.kneeTorqueNm = kpKnee * (frame.targetKneeDeg - kneeDeg) - kdKnee * kneeVel + gravKnee;

        computeForwardKinematics(hipDeg, kneeDeg, frame.footX_m, frame.footY_m);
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
    out << "step,time_s,hip_deg,knee_deg,knee_vel,foot_load,phase,conf,hip_tau_nm,knee_tau_nm,foot_x_m,foot_y_m,safety\n";
    out << std::fixed << std::setprecision(4);
    for (const auto& f : history_) {
        out << f.stepIndex << "," << f.timeSec << "," << f.hipDeg << "," << f.kneeDeg << ","
            << f.kneeVelDegPerSec << "," << f.footLoad << "," << gaitPhaseToString(f.predictedPhase) << ","
            << f.confidence << "," << f.hipTorqueNm << "," << f.kneeTorqueNm << ","
            << f.footX_m << "," << f.footY_m << "," << (f.safetyOk ? "OK" : "SAFE_STOP") << "\n";
    }
}

void ExoskeletonController::displaySummary(std::ostream& os) const {
    os << "=== Сводка модуля «Контур-МК» ===\n";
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

} // namespace kontur
