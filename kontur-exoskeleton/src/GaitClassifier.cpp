#include "GaitClassifier.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <stdexcept>

namespace kontur {

GaitClassifier::GaitClassifier(int k) : k_(k) {
    if (k_ <= 0) {
        throw std::invalid_argument("Параметр k классификатора k-NN должен быть положительным");
    }
    // Базовые биомеханические прототипы 4 фаз цикла шага (сагиттальная плоскость)
    prototypes_ = {
        // Loading (принятие нагрузки: бедро впереди, колено слегка сгибается, нагрузка растёт)
        {21.0, 11.0,  60.0, 0.45, GaitPhase::Loading},
        {18.0, 16.0,  40.0, 0.68, GaitPhase::Loading},
        {14.0, 18.0,  15.0, 0.80, GaitPhase::Loading},

        // Stance (опора: высокая нагрузка >= 0.85, колено стабильно, бедро уходит назад)
        { 5.0, 11.0, -25.0, 0.95, GaitPhase::Stance},
        {-4.0,  6.0, -10.0, 0.96, GaitPhase::Stance},
        {-12.0, 6.0,  10.0, 0.93, GaitPhase::Stance},

        // PreSwing (подготовка переноса: колено начинает быстро сгибаться, нагрузка падает)
        {-19.0, 18.0, 120.0, 0.60, GaitPhase::PreSwing},
        {-17.0, 30.0, 160.0, 0.35, GaitPhase::PreSwing},
        {-14.0, 42.0, 175.0, 0.18, GaitPhase::PreSwing},

        // Swing (перенос конечности: нагрузка близка к 0, высокое сгибание -> вынос бедра вперёд)
        { -4.0, 58.0,  60.0, 0.02, GaitPhase::Swing},
        { 10.0, 46.0, -130.0, 0.02, GaitPhase::Swing},
        { 20.0, 15.0, -140.0, 0.02, GaitPhase::Swing},
    };
}

void GaitClassifier::addPrototype(const FeatureSample& sample) {
    prototypes_.push_back(sample);
}

std::pair<GaitPhase, double> GaitClassifier::classify(double hipDeg, double kneeDeg,
                                                      double kneeVelDegPerSec,
                                                      double footLoad) const {
    if (prototypes_.empty()) {
        throw std::runtime_error("База прототипов классификатора пуста");
    }

    struct Neighbor {
        double dist;
        GaitPhase label;
    };

    std::vector<Neighbor> neighbors;
    neighbors.reserve(prototypes_.size());

    for (const auto& p : prototypes_) {
        double dHip = (hipDeg - p.hipDeg) / 25.0;
        double dKnee = (kneeDeg - p.kneeDeg) / 35.0;
        double dVel = (kneeVelDegPerSec - p.kneeVelDegPerSec) / 140.0;
        double dLoad = (footLoad - p.footLoad) / 0.45;
        double dist = std::sqrt(dHip * dHip + dKnee * dKnee + dVel * dVel + dLoad * dLoad);
        neighbors.push_back({dist, p.label});
    }

    int effectiveK = std::min<int>(k_, static_cast<int>(neighbors.size()));
    std::partial_sort(neighbors.begin(), neighbors.begin() + effectiveK, neighbors.end(),
                      [](const Neighbor& a, const Neighbor& b) { return a.dist < b.dist; });

    std::map<GaitPhase, double> weights;
    double totalWeight = 0.0;
    for (int i = 0; i < effectiveK; ++i) {
        double w = 1.0 / (neighbors[i].dist + 0.05);
        weights[neighbors[i].label] += w;
        totalWeight += w;
    }

    GaitPhase bestPhase = neighbors[0].label;
    double bestWeight = -1.0;
    for (const auto& kv : weights) {
        if (kv.second > bestWeight) {
            bestWeight = kv.second;
            bestPhase = kv.first;
        }
    }

    double confidence = (totalWeight > 0.0) ? (bestWeight / totalWeight) : 0.0;
    return {bestPhase, confidence};
}

} // namespace kontur
