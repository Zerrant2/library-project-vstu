/**
 * @file SafetyMonitor.h
 * @brief Модуль контроля биомеханической безопасности и аварийного останова (SafeStop).
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-07
 * @version 2.1.0
 */

#ifndef KONTUR_SAFETY_MONITOR_H
#define KONTUR_SAFETY_MONITOR_H

#include "GaitTypes.h"
#include <string>

namespace kontur {

/** @brief Анатомические и приводные ограничения безопасной работы экзоскелета. */
struct SafetyLimits {
    double minHipDeg = -20.0;           ///< Минимальный угол разгибания бедра, град.
    double maxHipDeg = 45.0;            ///< Максимальный угол сгибания бедра, град.
    double minKneeDeg = -2.0;           ///< Минимальный угол разгибания колена, град.
    double maxKneeDeg = 75.0;           ///< Максимальный угол сгибания колена, град.
    double maxKneeVelDegPerSec = 360.0; ///< Предельная угловая скорость колена, град/с.
    double maxHipTorqueNm = 65.0;       ///< Предельный момент привода бедра, Н·м.
    double maxKneeTorqueNm = 55.0;      ///< Предельный момент привода колена, Н·м.
    double minConfidence = 0.50;        ///< Порог достоверности классификатора k-NN.
};

/**
 * @brief Монитор безопасности контура управления экзоскелетом.
 *
 * Проверяет углы суставов, угловую скорость и достоверность классификации на каждом такте;
 * при нарушении переводит систему в режим SafeStop с обнулением управляющих моментов.
 */
class SafetyMonitor {
private:
    SafetyLimits limits_;      ///< Активный профиль ограничений пациента.
    bool emergencyStop_;       ///< Флаг активного аварийного останова SafeStop.
    std::string lastIncident_; ///< Описание причины последнего срабатывания.

public:
    /** @brief Создаёт монитор безопасности с заданными пределами. @param limits Профиль ограничений. */
    explicit SafetyMonitor(const SafetyLimits& limits = SafetyLimits{});

    /** @brief Возвращает текущие ограничения безопасности. @return Константная ссылка на SafetyLimits. */
    const SafetyLimits& getLimits() const { return limits_; }

    /** @brief Проверяет, активен ли аварийный останов. @return true при активном SafeStop. */
    bool isEmergencyStop() const { return emergencyStop_; }

    /** @brief Возвращает причину последнего аварийного останова. @return Текст инцидента. */
    const std::string& getLastIncident() const { return lastIncident_; }

    /**
     * @brief Проверяет кадр телеметрии и ограничивает управляющие моменты в допустимом коридоре.
     * @param[in,out] frame Кадр телеметрии; при нарушении обнуляет моменты и устанавливает safetyOk = false.
     * @return true, если кадр прошёл контроль безопасности; false при активации SafeStop.
     */
    bool validateAndClamp(TelemetryFrame& frame);

    /** @brief Принудительно активирует аварийный останов SafeStop. @param reason Причина останова. */
    void triggerEmergencyStop(const std::string& reason);

    /** @brief Сбрасывает состояние SafeStop после подтверждения оператором. */
    void resetEmergencyStop();
};

} // namespace kontur

#endif // KONTUR_SAFETY_MONITOR_H
