/**
 * @file GaitTypes.h
 * @brief Базовые типы фаз цикла шага и структуры кадра телеметрии модуля «Контур-МК».
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-07
 * @version 2.1.0
 */

#ifndef KONTUR_GAIT_TYPES_H
#define KONTUR_GAIT_TYPES_H

#include <string>

namespace kontur {

/**
 * @brief Фазы цикла шага экзоскелета нижних конечностей в сагиттальной плоскости.
 */
enum class GaitPhase {
    Loading,  ///< Принятие нагрузки (амортизация удара пяткой).
    Stance,   ///< Опорная фаза (стабилизация колена и перенос центра масс).
    PreSwing, ///< Подготовка переноса (начало сгибания колена, разгрузка стопы).
    Swing     ///< Перенос конечности вперёд (максимальное сгибание и вынос).
};

/**
 * @brief Преобразует значение фазы шага в строковое представление.
 * @param phase Фаза цикла шага.
 * @return Строковый идентификатор фазы ("loading", "stance", "pre_swing", "swing").
 */
inline std::string gaitPhaseToString(GaitPhase phase) {
    switch (phase) {
        case GaitPhase::Loading:  return "loading";
        case GaitPhase::Stance:   return "stance";
        case GaitPhase::PreSwing: return "pre_swing";
        case GaitPhase::Swing:    return "swing";
    }
    return "unknown";
}

/**
 * @brief Полный кадр телеметрии и управления на одном такте симуляции.
 */
struct TelemetryFrame {
    int stepIndex = 0;               ///< Порядковый индекс отсчёта в цикле шага.
    double timeSec = 0.0;            ///< Временная метка отсчёта, с.
    double hipDeg = 0.0;             ///< Измеренный угол тазобедренного сустава, град.
    double kneeDeg = 0.0;            ///< Измеренный угол коленного сустава, град.
    double kneeVelDegPerSec = 0.0;   ///< Угловая скорость коленного сустава, град/с.
    double footLoad = 0.0;           ///< Нормированная реакция опоры стопы, ед. веса тела (BW).
    double emgLevel = 0.0;           ///< Нормированная поверхностная ЭМГ-активность, [0..1].
    GaitPhase predictedPhase = GaitPhase::Stance; ///< Распознанная фаза шага.
    double confidence = 1.0;         ///< Достоверность классификации k-NN, [0..1].
    double targetHipDeg = 0.0;       ///< Целевой угол бедра по стратегии, град.
    double targetKneeDeg = 0.0;      ///< Целевой угол колена по стратегии, град.
    double hipTorqueNm = 0.0;        ///< Управляющий момент привода бедра, Н·м.
    double kneeTorqueNm = 0.0;       ///< Управляющий момент привода колена, Н·м.
    double footX_m = 0.0;            ///< Продольная координата стопы (прямая кинематика), м.
    double footY_m = 0.0;            ///< Вертикальная координата стопы (прямая кинематика), м.
    bool safetyOk = true;            ///< Признак прохождения проверки SafetyMonitor.
    std::string safetyReason;        ///< Диагностическое сообщение SafetyMonitor.
};

} // namespace kontur

#endif // KONTUR_GAIT_TYPES_H
