#include "MotionStrategy.h"
#include <cmath>
#include <stdexcept>

namespace kontur {

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double kDegToRad = kPi / 180.0;

void computeImpedanceTorque(const TelemetryFrame& measured,
                            double targetHipDeg, double targetKneeDeg,
                            double kpHip, double kpKnee, double kdKnee,
                            double& hipTorqueNm, double& kneeTorqueNm) {
    double gravHip = 14.5 * std::sin(measured.hipDeg * kDegToRad);
    double gravKnee = 6.2 * std::sin((measured.hipDeg - measured.kneeDeg) * kDegToRad);
    hipTorqueNm = kpHip * (targetHipDeg - measured.hipDeg) + gravHip;
    kneeTorqueNm = kpKnee * (targetKneeDeg - measured.kneeDeg) - kdKnee * measured.kneeVelDegPerSec + gravKnee;
}
} // namespace

void LevelWalkingStrategy::computeControl(double cyclePhase, const TelemetryFrame& measured,
                                          double& targetHipDeg, double& targetKneeDeg,
                                          double& hipTorqueNm, double& kneeTorqueNm) const {
    targetHipDeg = 18.0 * std::cos(2.0 * kPi * cyclePhase) + 3.5 * std::sin(4.0 * kPi * cyclePhase) + 3.0;
    targetKneeDeg = 4.0
        + 14.0 * std::exp(-std::pow((cyclePhase - 0.14) / 0.08, 2.0))
        + 58.0 * std::exp(-std::pow((cyclePhase - 0.72) / 0.13, 2.0));
    computeImpedanceTorque(measured, targetHipDeg, targetKneeDeg, 1.6, 1.3, 0.06, hipTorqueNm, kneeTorqueNm);
}

void StairClimbStrategy::computeControl(double cyclePhase, const TelemetryFrame& measured,
                                        double& targetHipDeg, double& targetKneeDeg,
                                        double& hipTorqueNm, double& kneeTorqueNm) const {
    // Подъём по лестнице: повышенное сгибание бедра (до ~38 deg) и колена (до ~68 deg)
    targetHipDeg = 16.0 + 21.0 * std::cos(2.0 * kPi * (cyclePhase - 0.08));
    targetKneeDeg = 12.0 + 56.0 * std::exp(-std::pow((cyclePhase - 0.65) / 0.18, 2.0));
    computeImpedanceTorque(measured, targetHipDeg, targetKneeDeg, 2.1, 1.75, 0.07, hipTorqueNm, kneeTorqueNm);
}

void SitToStandStrategy::computeControl(double cyclePhase, const TelemetryFrame& measured,
                                        double& targetHipDeg, double& targetKneeDeg,
                                        double& hipTorqueNm, double& kneeTorqueNm) const {
    // Вставание со стула: плавное S-образное разгибание бедра и колена из согнутого положения
    double s = 0.5 * (1.0 - std::cos(kPi * cyclePhase));
    targetHipDeg = 40.0 * (1.0 - s);
    targetKneeDeg = 68.0 * (1.0 - s) + 3.0 * s;
    computeImpedanceTorque(measured, targetHipDeg, targetKneeDeg, 2.4, 2.0, 0.08, hipTorqueNm, kneeTorqueNm);
}

AdaptiveEmgStrategy::AdaptiveEmgStrategy(double emgGain) : emgGain_(emgGain) {
    if (emgGain_ < 0.0 || emgGain_ > 3.0) {
        throw std::invalid_argument("Коэффициент ЭМГ-адаптации должен быть в диапазоне [0.0; 3.0]");
    }
}

void AdaptiveEmgStrategy::computeControl(double cyclePhase, const TelemetryFrame& measured,
                                         double& targetHipDeg, double& targetKneeDeg,
                                         double& hipTorqueNm, double& kneeTorqueNm) const {
    targetHipDeg = 18.0 * std::cos(2.0 * kPi * cyclePhase) + 3.5 * std::sin(4.0 * kPi * cyclePhase) + 3.0;
    targetKneeDeg = 4.0
        + 14.0 * std::exp(-std::pow((cyclePhase - 0.14) / 0.08, 2.0))
        + 58.0 * std::exp(-std::pow((cyclePhase - 0.72) / 0.13, 2.0));

    // Интеллектуальная адаптация жёсткости импеданса по уровню мышечной активности ЭМГ:
    // при высоком усилии пользователя контроллер усиливает ассистирующий момент пропорционально ЭМГ
    double scale = 1.0 + emgGain_ * measured.emgLevel;
    computeImpedanceTorque(measured, targetHipDeg, targetKneeDeg,
                           1.6 * scale, 1.3 * scale, 0.055, hipTorqueNm, kneeTorqueNm);
}

} // namespace kontur
