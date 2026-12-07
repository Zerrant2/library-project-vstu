/**
 * @file GaitClassifier.h
 * @brief Классификатор фаз цикла шага методом k ближайших соседей (k-NN).
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-07
 * @version 2.1.0
 */

#ifndef KONTUR_GAIT_CLASSIFIER_H
#define KONTUR_GAIT_CLASSIFIER_H

#include "GaitTypes.h"
#include <utility>
#include <vector>

namespace kontur {

/** @brief Эталонный вектор признаков фазы цикла шага для k-NN классификатора. */
struct FeatureSample {
    double hipDeg;           ///< Угол бедра, град.
    double kneeDeg;          ///< Угол колена, град.
    double kneeVelDegPerSec; ///< Угловая скорость колена, град/с.
    double footLoad;         ///< Нормированная нагрузка стопы, BW.
    GaitPhase label;         ///< Метка класса фазы походки.
};

/**
 * @brief Взвешенный классификатор фаз походки методом k ближайших соседей (k-NN).
 *
 * Распознаёт 4 фазы шага (Loading, Stance, PreSwing, Swing) по 4D-вектору сенсорных
 * признаков и вычисляет нормированную достоверность классификации [0; 1].
 */
class GaitClassifier {
private:
    int k_;                               ///< Число ближайших соседей (по умолчанию 3).
    std::vector<FeatureSample> prototypes_; ///< База биомеханических эталонов.

public:
    /**
     * @brief Создаёт классификатор k-NN с предобученной базой биомеханических эталонов.
     * @param k Количество ближайших соседей (k > 0).
     * @throws std::invalid_argument При k <= 0.
     */
    explicit GaitClassifier(int k = 3);

    /** @brief Возвращает параметр k классификатора. @return Число соседей k. */
    int getK() const { return k_; }

    /** @brief Возвращает количество эталонных прототипов в базе. @return Число прототипов. */
    std::size_t getPrototypeCount() const { return prototypes_.size(); }

    /** @brief Добавляет дополнительный калибровочный прототип пациента. @param sample Вектор признаков и метка. */
    void addPrototype(const FeatureSample& sample);

    /**
     * @brief Выполняет классификацию текущего такта по сенсорным признакам.
     * @param hipDeg Угол тазобедренного сустава, град.
     * @param kneeDeg Угол коленного сустава, град.
     * @param kneeVelDegPerSec Угловая скорость колена, град/с.
     * @param footLoad Реакция опоры стопы, BW.
     * @return Пара {распознанная фаза GaitPhase, достоверность [0; 1]}.
     * @throws std::runtime_error Если база прототипов пуста.
     */
    std::pair<GaitPhase, double> classify(double hipDeg, double kneeDeg,
                                          double kneeVelDegPerSec, double footLoad) const;
};

} // namespace kontur

#endif // KONTUR_GAIT_CLASSIFIER_H
