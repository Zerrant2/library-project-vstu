#ifndef KONTUR_GAIT_CLASSIFIER_H
#define KONTUR_GAIT_CLASSIFIER_H

#include "GaitTypes.h"
#include <utility>
#include <vector>

namespace kontur {

struct FeatureSample {
    double hipDeg;
    double kneeDeg;
    double kneeVelDegPerSec;
    double footLoad;
    GaitPhase label;
};

class GaitClassifier {
private:
    int k_;
    std::vector<FeatureSample> prototypes_;

public:
    explicit GaitClassifier(int k = 3);

    int getK() const { return k_; }
    std::size_t getPrototypeCount() const { return prototypes_.size(); }
    void addPrototype(const FeatureSample& sample);

    std::pair<GaitPhase, double> classify(double hipDeg, double kneeDeg,
                                          double kneeVelDegPerSec, double footLoad) const;
};

} // namespace kontur

#endif // KONTUR_GAIT_CLASSIFIER_H
