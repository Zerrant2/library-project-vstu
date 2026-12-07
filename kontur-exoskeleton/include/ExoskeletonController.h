/**
 * @file ExoskeletonController.h
 * @brief Главный контроллер цикла управления экзоскелетом (паттерн Meyers Singleton).
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-07
 * @version 2.1.0
 */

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

/**
 * @brief Центральный контроллер планирования и безопасного управления движением «Контур-МК».
 *
 * Реализует потокобезопасный порождающий паттерн Meyers Singleton (гарантируя единственный
 * диспетчер приводов и безопасности), агрегирует полиморфные датчики (в т.ч. декорированные)
 * и делегирует расчёт управляющих моментов активной стратегии MotionStrategy.
 * @see MotionStrategy, SensorFactory, SensorFilterDecorator, SafetyMonitor
 */
class ExoskeletonController {
private:
    std::vector<std::shared_ptr<Sensor>> sensors_; ///< Подключённые датчики (возможно, декорированные).
    GaitClassifier classifier_;                    ///< Классификатор фаз шага k-NN.
    SafetyMonitor safety_;                         ///< Монитор биомеханической безопасности.
    std::unique_ptr<MotionStrategy> strategy_;     ///< Активная стратегия управления движением.
    std::vector<TelemetryFrame> history_;          ///< Журнал кадров телеметрии последнего запуска.
    double thighLengthM_;                          ///< Длина звена бедра, м.
    double shankLengthM_;                          ///< Длина звена голени, м.

    /** @brief Закрытый конструктор Singleton. */
    ExoskeletonController();

    /** @brief Вычисляет прямую 2-звенную кинематику стопы в сагиттальной плоскости. */
    void computeForwardKinematics(double hipDeg, double kneeDeg,
                                  double& footX_m, double& footY_m) const;

public:
    /**
     * @brief Возвращает единственный глобальный экземпляр контроллера (Meyers Singleton).
     * @return Ссылка на единственный объект ExoskeletonController.
     */
    static ExoskeletonController& getInstance();

    ExoskeletonController(const ExoskeletonController&) = delete;
    ExoskeletonController& operator=(const ExoskeletonController&) = delete;
    ExoskeletonController(ExoskeletonController&&) = delete;
    ExoskeletonController& operator=(ExoskeletonController&&) = delete;

    /**
     * @brief Задаёт антропометрические длины бедра и голени пациента.
     * @param thighLengthM Длина бедра (> 0.1 м).
     * @param shankLengthM Длина голени (> 0.1 м).
     * @throws std::invalid_argument При недопустимых длинах звеньев.
     */
    void configureLinkLengths(double thighLengthM, double shankLengthM);

    /**
     * @brief Устанавливает активную стратегию управления движением (Strategy).
     * @param strategy Умный указатель на новую стратегию (не nullptr).
     * @throws std::invalid_argument Если передан nullptr.
     */
    void setMotionStrategy(std::unique_ptr<MotionStrategy> strategy);

    /** @brief Возвращает имя текущей стратегии управления. @return Имя стратегии. */
    std::string getMotionStrategyName() const;

    /**
     * @brief Подключает полиморфный датчик (или цепочку декораторов) к шине контроллера.
     * @param sensor Умный указатель на датчик (не nullptr).
     * @throws std::invalid_argument Если передан nullptr.
     */
    void addSensor(std::shared_ptr<Sensor> sensor);

    /** @brief Возвращает число подключённых датчиков. @return Количество сенсоров. */
    std::size_t getSensorCount() const { return sensors_.size(); }

    /** @brief Возвращает список подключённых датчиков. @return Константная ссылка на вектор. */
    const std::vector<std::shared_ptr<Sensor>>& getSensors() const { return sensors_; }

    /** @brief Возвращает изменяемую ссылку на монитор безопасности. @return Ссылка на SafetyMonitor. */
    SafetyMonitor& getSafetyMonitor() { return safety_; }

    /** @brief Возвращает константную ссылку на монитор безопасности. @return Константная ссылка на SafetyMonitor. */
    const SafetyMonitor& getSafetyMonitor() const { return safety_; }

    /** @brief Возвращает историю телеметрии последнего запуска. @return Вектор TelemetryFrame. */
    const std::vector<TelemetryFrame>& getHistory() const { return history_; }

    /**
     * @brief Выполняет симуляцию полного цикла шага с классификацией, управлением и контролем безопасности.
     * @param frames Число тактов симуляции (по умолчанию 60).
     * @param cycleDurationSec Длительность шага в секундах (по умолчанию 1.2 с).
     * @return Вектор сформированных кадров телеметрии.
     * @throws std::invalid_argument При неположительных параметрах.
     * @throws std::runtime_error Если не подключено ни одного датчика.
     */
    std::vector<TelemetryFrame> runGaitCycle(int frames = 60, double cycleDurationSec = 1.2);

    /**
     * @brief Экспортирует накопленную телеметрию в текстовый CSV-файл.
     * @param filename Путь к выходному файлу.
     * @throws std::runtime_error Если история пуста или файл недоступен для записи.
     */
    void exportCsv(const std::string& filename) const;

    /** @brief Выводит сводный отчёт по датчикам, стратегии, моментам и безопасности. @param os Поток вывода. */
    void displaySummary(std::ostream& os = std::cout) const;

    /** @brief Очищает накопленную телеметрию. */
    void clearHistory() { history_.clear(); }

    /** @brief Сбрасывает состояние контроллера к заводским значениям (для переконфигурации и модульных тестов). */
    void reset();
};

} // namespace kontur

#endif // KONTUR_EXOSKELETON_CONTROLLER_H
