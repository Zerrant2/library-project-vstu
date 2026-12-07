#ifndef KONTUR_EXOSKELETON_CONTROLLER_H
#define KONTUR_EXOSKELETON_CONTROLLER_H

#include "GaitClassifier.h"
#include "GaitTypes.h"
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
    std::vector<TelemetryFrame> history_;
    double thighLengthM_;
    double shankLengthM_;

    void computeForwardKinematics(double hipDeg, double kneeDeg,
                                  double& footX_m, double& footY_m) const;

public:
    ExoskeletonController(double thighLengthM = 0.43, double shankLengthM = 0.41);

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
};

} // namespace kontur

#endif // KONTUR_EXOSKELETON_CONTROLLER_H
