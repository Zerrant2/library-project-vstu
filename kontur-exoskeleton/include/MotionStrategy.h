#ifndef KONTUR_MOTION_STRATEGY_H
#define KONTUR_MOTION_STRATEGY_H

#include "GaitTypes.h"
#include <string>

namespace kontur {

class MotionStrategy {
public:
    virtual ~MotionStrategy() = default;

    virtual std::string getName() const = 0;

    virtual void computeControl(double cyclePhase,
                                const TelemetryFrame& measured,
                                double& targetHipDeg,
                                double& targetKneeDeg,
                                double& hipTorqueNm,
                                double& kneeTorqueNm) const = 0;
};

class LevelWalkingStrategy : public MotionStrategy {
public:
    std::string getName() const override { return "LevelWalking"; }
    void computeControl(double cyclePhase, const TelemetryFrame& measured,
                        double& targetHipDeg, double& targetKneeDeg,
                        double& hipTorqueNm, double& kneeTorqueNm) const override;
};

class StairClimbStrategy : public MotionStrategy {
public:
    std::string getName() const override { return "StairClimb"; }
    void computeControl(double cyclePhase, const TelemetryFrame& measured,
                        double& targetHipDeg, double& targetKneeDeg,
                        double& hipTorqueNm, double& kneeTorqueNm) const override;
};

class SitToStandStrategy : public MotionStrategy {
public:
    std::string getName() const override { return "SitToStand"; }
    void computeControl(double cyclePhase, const TelemetryFrame& measured,
                        double& targetHipDeg, double& targetKneeDeg,
                        double& hipTorqueNm, double& kneeTorqueNm) const override;
};

class AdaptiveEmgStrategy : public MotionStrategy {
private:
    double emgGain_;

public:
    explicit AdaptiveEmgStrategy(double emgGain = 0.85);
    std::string getName() const override { return "AdaptiveEMG"; }
    void computeControl(double cyclePhase, const TelemetryFrame& measured,
                        double& targetHipDeg, double& targetKneeDeg,
                        double& hipTorqueNm, double& kneeTorqueNm) const override;
};

} // namespace kontur

#endif // KONTUR_MOTION_STRATEGY_H
