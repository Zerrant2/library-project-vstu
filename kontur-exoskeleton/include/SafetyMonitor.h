#ifndef KONTUR_SAFETY_MONITOR_H
#define KONTUR_SAFETY_MONITOR_H

#include "GaitTypes.h"
#include <string>

namespace kontur {

struct SafetyLimits {
    double minHipDeg = -20.0;
    double maxHipDeg = 45.0;
    double minKneeDeg = -2.0;
    double maxKneeDeg = 75.0;
    double maxKneeVelDegPerSec = 360.0;
    double maxHipTorqueNm = 65.0;
    double maxKneeTorqueNm = 55.0;
    double minConfidence = 0.50;
};

class SafetyMonitor {
private:
    SafetyLimits limits_;
    bool emergencyStop_;
    std::string lastIncident_;

public:
    explicit SafetyMonitor(const SafetyLimits& limits = SafetyLimits{});

    const SafetyLimits& getLimits() const { return limits_; }
    bool isEmergencyStop() const { return emergencyStop_; }
    const std::string& getLastIncident() const { return lastIncident_; }

    bool validateAndClamp(TelemetryFrame& frame);
    void triggerEmergencyStop(const std::string& reason);
    void resetEmergencyStop();
};

} // namespace kontur

#endif // KONTUR_SAFETY_MONITOR_H
