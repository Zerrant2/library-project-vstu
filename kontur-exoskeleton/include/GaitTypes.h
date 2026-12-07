#ifndef KONTUR_GAIT_TYPES_H
#define KONTUR_GAIT_TYPES_H

#include <string>

namespace kontur {

enum class GaitPhase {
    Loading,
    Stance,
    PreSwing,
    Swing
};

inline std::string gaitPhaseToString(GaitPhase phase) {
    switch (phase) {
        case GaitPhase::Loading:  return "loading";
        case GaitPhase::Stance:   return "stance";
        case GaitPhase::PreSwing: return "pre_swing";
        case GaitPhase::Swing:    return "swing";
    }
    return "unknown";
}

struct TelemetryFrame {
    int stepIndex = 0;
    double timeSec = 0.0;
    double hipDeg = 0.0;
    double kneeDeg = 0.0;
    double kneeVelDegPerSec = 0.0;
    double footLoad = 0.0;
    double emgLevel = 0.0;
    GaitPhase predictedPhase = GaitPhase::Stance;
    double confidence = 1.0;
    double targetHipDeg = 0.0;
    double targetKneeDeg = 0.0;
    double hipTorqueNm = 0.0;
    double kneeTorqueNm = 0.0;
    double footX_m = 0.0;
    double footY_m = 0.0;
    bool safetyOk = true;
    std::string safetyReason;
};

} // namespace kontur

#endif // KONTUR_GAIT_TYPES_H
