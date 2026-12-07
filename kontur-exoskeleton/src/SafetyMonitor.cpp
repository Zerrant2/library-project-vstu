#include "SafetyMonitor.h"
#include <algorithm>
#include <cmath>

namespace kontur {

SafetyMonitor::SafetyMonitor(const SafetyLimits& limits)
    : limits_(limits), emergencyStop_(false), lastIncident_("") {}

bool SafetyMonitor::validateAndClamp(TelemetryFrame& frame) {
    if (emergencyStop_) {
        frame.hipTorqueNm = 0.0;
        frame.kneeTorqueNm = 0.0;
        frame.safetyOk = false;
        frame.safetyReason = "Активен аварийный останов (SafeStop): " + lastIncident_;
        return false;
    }

    if (frame.hipDeg < limits_.minHipDeg || frame.hipDeg > limits_.maxHipDeg) {
        triggerEmergencyStop("Превышен анатомический предел угла бедра");
        frame.hipTorqueNm = 0.0;
        frame.kneeTorqueNm = 0.0;
        frame.safetyOk = false;
        frame.safetyReason = lastIncident_;
        return false;
    }

    if (frame.kneeDeg < limits_.minKneeDeg || frame.kneeDeg > limits_.maxKneeDeg) {
        triggerEmergencyStop("Превышен анатомический предел угла колена");
        frame.hipTorqueNm = 0.0;
        frame.kneeTorqueNm = 0.0;
        frame.safetyOk = false;
        frame.safetyReason = lastIncident_;
        return false;
    }

    if (std::abs(frame.kneeVelDegPerSec) > limits_.maxKneeVelDegPerSec) {
        triggerEmergencyStop("Превышена допустимая угловая скорость колена");
        frame.hipTorqueNm = 0.0;
        frame.kneeTorqueNm = 0.0;
        frame.safetyOk = false;
        frame.safetyReason = lastIncident_;
        return false;
    }

    if (frame.confidence < limits_.minConfidence) {
        triggerEmergencyStop("Низкая достоверность классификации фазы шага");
        frame.hipTorqueNm = 0.0;
        frame.kneeTorqueNm = 0.0;
        frame.safetyOk = false;
        frame.safetyReason = lastIncident_;
        return false;
    }

    // Мягкое ограничение управляющих моментов на уровне привода
    frame.hipTorqueNm = std::clamp(frame.hipTorqueNm, -limits_.maxHipTorqueNm, limits_.maxHipTorqueNm);
    frame.kneeTorqueNm = std::clamp(frame.kneeTorqueNm, -limits_.maxKneeTorqueNm, limits_.maxKneeTorqueNm);
    frame.safetyOk = true;
    frame.safetyReason = "OK";
    return true;
}

void SafetyMonitor::triggerEmergencyStop(const std::string& reason) {
    emergencyStop_ = true;
    lastIncident_ = reason.empty() ? "Ручной аварийный останов" : reason;
}

void SafetyMonitor::resetEmergencyStop() {
    emergencyStop_ = false;
    lastIncident_.clear();
}

} // namespace kontur
