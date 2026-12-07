/**
 * @file SensorFilterDecorator.h
 * @brief Структурный паттерн Decorator для цифровой фильтрации сигналов датчиков.
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-07
 * @version 2.1.0
 */

#ifndef KONTUR_SENSOR_FILTER_DECORATOR_H
#define KONTUR_SENSOR_FILTER_DECORATOR_H

#include "Sensor.h"
#include <memory>
#include <string>

namespace kontur {

/**
 * @brief Базовый декоратор цифровой предобработки сенсорного сигнала (Decorator).
 * @see LowPassFilterDecorator, SpikeClampDecorator, CalibrationOffsetDecorator
 */
class SensorFilterDecorator : public Sensor {
protected:
    std::shared_ptr<Sensor> wrapped_; ///< Оборачиваемый датчик или предыдущий фильтр.

public:
    /**
     * @brief Конструктор базового декоратора.
     * @param wrapped Указатель на оборачиваемый датчик (не может быть nullptr).
     * @throws std::invalid_argument Если передан пустой указатель.
     */
    explicit SensorFilterDecorator(std::shared_ptr<Sensor> wrapped);

    /** @brief Возвращает внутренний объект Sensor. @return Умный указатель на обёрнутый сенсор. */
    const std::shared_ptr<Sensor>& getWrapped() const { return wrapped_; }

    /** @copydoc Sensor::isHealthy */
    bool isHealthy() const override { return wrapped_->isHealthy(); }
    /** @copydoc Sensor::setHealthy */
    void setHealthy(bool status) override { wrapped_->setHealthy(status); }
    /** @copydoc Sensor::getType */
    std::string getType() const override { return wrapped_->getType(); }
    /** @copydoc Sensor::display */
    void display(std::ostream& os = std::cout) const override;
};

/** @brief Экспоненциальный фильтр нижних частот (ФНЧ) первого порядка. */
class LowPassFilterDecorator : public SensorFilterDecorator {
private:
    double alpha_;    ///< Коэффициент сглаживания (0; 1].
    bool initialized_; ///< Флаг первого отсчёта.
    double filtered_;  ///< Текущее сглаженное значение.

public:
    /**
     * @brief Создаёт ФНЧ-декоратор.
     * @param wrapped Оборачиваемый датчик.
     * @param alpha Коэффициент сглаживания в (0.0; 1.0].
     * @throws std::invalid_argument При некорректном alpha.
     */
    LowPassFilterDecorator(std::shared_ptr<Sensor> wrapped, double alpha = 0.45);
    /** @copydoc Sensor::readValue */
    double readValue(double cyclePhase) override;
    /** @copydoc Sensor::display */
    void display(std::ostream& os = std::cout) const override;
};

/** @brief Декоратор ограничения импульсных выбросов (slew-rate limiter). */
class SpikeClampDecorator : public SensorFilterDecorator {
private:
    double maxStepDelta_; ///< Максимально допустимое изменение за такт.
    bool initialized_;    ///< Флаг инициализации.
    double prevOutput_;   ///< Предыдущее выходное значение.

public:
    /**
     * @brief Создаёт фильтр подавления выбросов.
     * @param wrapped Оборачиваемый датчик.
     * @param maxStepDelta Максимальный скачок за один такт (> 0).
     * @throws std::invalid_argument При maxStepDelta <= 0.
     */
    SpikeClampDecorator(std::shared_ptr<Sensor> wrapped, double maxStepDelta = 15.0);
    /** @copydoc Sensor::readValue */
    double readValue(double cyclePhase) override;
    /** @copydoc Sensor::display */
    void display(std::ostream& os = std::cout) const override;
};

/** @brief Декоратор компенсации систематического смещения нуля датчика. */
class CalibrationOffsetDecorator : public SensorFilterDecorator {
private:
    double offset_; ///< Калибровочная поправка, прибавляемая к измерению.

public:
    /**
     * @brief Создаёт декоратор калибровки смещения.
     * @param wrapped Оборачиваемый датчик.
     * @param offset Калибровочная поправка.
     */
    CalibrationOffsetDecorator(std::shared_ptr<Sensor> wrapped, double offset);
    /** @copydoc Sensor::readValue */
    double readValue(double cyclePhase) override;
    /** @copydoc Sensor::display */
    void display(std::ostream& os = std::cout) const override;
};

/**
 * @brief Разворачивает цепочку декораторов до исходного конкретного датчика.
 * @param sensor Возможно декорированный указатель на датчик.
 * @return Указатель на внутренний датчик без обёрток.
 */
std::shared_ptr<Sensor> unwrapSensor(std::shared_ptr<Sensor> sensor);

} // namespace kontur

#endif // KONTUR_SENSOR_FILTER_DECORATOR_H
