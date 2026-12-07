#ifndef KONTUR_EXOSKELETON_CONTROLLER_H
#define KONTUR_EXOSKELETON_CONTROLLER_H

#include "GaitClassifier.h"
#include "GaitTypes.h"
#include "MotionStrategy.h"
#include "SafetyMonitor.h"
#include "Sensor.h"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace kontur {

class ExoskeletonController {
private:
    std::vector<std::shared_ptr<Sensor>> sensors_;
    GaitClassifier classifier_;
    SafetyMonitor safety_;
    std::unique_ptr<MotionStrategy> strategy_;
    std::vector<TelemetryFrame> history_;
    double thighLengthM_;
    double shankLengthM_;

    ExoskeletonController();

    void computeForwardKinematics(double hipDeg, double kneeDeg,
                                  double& footX_m, double& footY_m) const;

public:
    static ExoskeletonController& getInstance();

    ExoskeletonController(const ExoskeletonController&) = delete;
    ExoskeletonController& operator=(const ExoskeletonController&) = delete;
    ExoskeletonController(ExoskeletonController&&) = delete;
    ExoskeletonController& operator=(ExoskeletonController&&) = delete;

    void configureLinkLengths(double thighLengthM, double shankLengthM);
    void setMotionStrategy(std::unique_ptr<MotionStrategy> strategy);
    std::string getMotionStrategyName() const;

    void addSensor(std::shared_ptr<Sensor> sensor);
    std::size_t getSensorCount() const { return sensors_.size(); }
    const std::vector<std::shared_ptr<Sensor>>& getSensors() const { return sensors_; }

    SafetyMonitor& getSafetyMonitor() { return safety_; }
    const SafetyMonitor& getSafetyMonitor() const { return safety_; }
    const std::vector<TelemetryFrame>& getHistory() const { return history_; }

    std::vector<TelemetryFrame> runGaitCycle(int frames = 60, double cycleDurationSec = 1.2);
    void exportCsv(const std::string& filename) const;
    void displaySummary(std::ostream& os = std::cout) const;
    void clearHistory() { history_.clear(); }
    void reset();
};

} // namespace kontur

#endif // KONTUR_EXOSKELETON_CONTROLLER_H
