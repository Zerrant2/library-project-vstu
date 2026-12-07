/**
 * @file MotionStrategy.h
 * @brief Поведенческий паттерн Strategy для выбора алгоритма управления движением экзоскелета.
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-07
 * @version 2.1.0
 */

#ifndef KONTUR_MOTION_STRATEGY_H
#define KONTUR_MOTION_STRATEGY_H

#include "GaitTypes.h"
#include <string>

namespace kontur {

/**
 * @brief Интерфейс стратегии планирования траектории и расчёта управляющих моментов (Strategy).
 * @see LevelWalkingStrategy, StairClimbStrategy, SitToStandStrategy, AdaptiveEmgStrategy
 */
class MotionStrategy {
public:
    /** @brief Виртуальный деструктор интерфейса стратегии. */
    virtual ~MotionStrategy() = default;

    /** @brief Возвращает имя активного режима движения. @return Строковое имя стратегии. */
    virtual std::string getName() const = 0;

    /**
     * @brief Вычисляет целевые углы и управляющие моменты суставов для текущего такта.
     * @param cyclePhase Нормированная фаза цикла шага [0.0; 1.0].
     * @param measured Измеренные сенсорные данные кадра.
     * @param[out] targetHipDeg Целевой угол бедра, град.
     * @param[out] targetKneeDeg Целевой угол колена, град.
     * @param[out] hipTorqueNm Управляющий момент тазобедренного привода, Н·м.
     * @param[out] kneeTorqueNm Управляющий момент коленного привода, Н·м.
     */
    virtual void computeControl(double cyclePhase,
                                const TelemetryFrame& measured,
                                double& targetHipDeg,
                                double& targetKneeDeg,
                                double& hipTorqueNm,
                                double& kneeTorqueNm) const = 0;
};

/** @brief Стратегия ровной ходьбы по горизонтальной поверхности. */
class LevelWalkingStrategy : public MotionStrategy {
public:
    /** @copydoc MotionStrategy::getName */
    std::string getName() const override { return "LevelWalking"; }
    /** @copydoc MotionStrategy::computeControl */
    void computeControl(double cyclePhase, const TelemetryFrame& measured,
                        double& targetHipDeg, double& targetKneeDeg,
                        double& hipTorqueNm, double& kneeTorqueNm) const override;
};

/** @brief Стратегия подъёма по лестнице с увеличенной амплитудой сгибания суставов. */
class StairClimbStrategy : public MotionStrategy {
public:
    /** @copydoc MotionStrategy::getName */
    std::string getName() const override { return "StairClimb"; }
    /** @copydoc MotionStrategy::computeControl */
    void computeControl(double cyclePhase, const TelemetryFrame& measured,
                        double& targetHipDeg, double& targetKneeDeg,
                        double& hipTorqueNm, double& kneeTorqueNm) const override;
};

/** @brief Стратегия плавного вставания из положения сидя (Sit-to-Stand). */
class SitToStandStrategy : public MotionStrategy {
public:
    /** @copydoc MotionStrategy::getName */
    std::string getName() const override { return "SitToStand"; }
    /** @copydoc MotionStrategy::computeControl */
    void computeControl(double cyclePhase, const TelemetryFrame& measured,
                        double& targetHipDeg, double& targetKneeDeg,
                        double& hipTorqueNm, double& kneeTorqueNm) const override;
};

/** @brief Интеллектуальная стратегия с адаптацией жёсткости импеданса по сигналу ЭМГ. */
class AdaptiveEmgStrategy : public MotionStrategy {
private:
    double emgGain_; ///< Коэффициент усиления жёсткости по уровню ЭМГ.

public:
    /**
     * @brief Создаёт адаптивную ЭМГ-стратегию управления.
     * @param emgGain Коэффициент усиления в диапазоне [0.0; 3.0].
     * @throws std::invalid_argument При выходе коэффициента за допустимые пределы.
     */
    explicit AdaptiveEmgStrategy(double emgGain = 0.85);
    /** @copydoc MotionStrategy::getName */
    std::string getName() const override { return "AdaptiveEMG"; }
    /** @copydoc MotionStrategy::computeControl */
    void computeControl(double cyclePhase, const TelemetryFrame& measured,
                        double& targetHipDeg, double& targetKneeDeg,
                        double& hipTorqueNm, double& kneeTorqueNm) const override;
};

} // namespace kontur

#endif // KONTUR_MOTION_STRATEGY_H
