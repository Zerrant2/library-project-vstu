/**
 * @file Sensor.h
 * @brief Объявление абстрактного датчика Sensor и конкретных сенсоров экзоскелета.
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-07
 * @version 2.1.0
 */

#ifndef KONTUR_SENSOR_H
#define KONTUR_SENSOR_H

#include <iostream>
#include <stdexcept>
#include <string>

namespace kontur {

/**
 * @brief Абстрактный базовый класс сенсора экзоскелета нижних конечностей.
 * @see ImuSensor, JointEncoderSensor, FootForceSensor, EmgSensor, SensorFilterDecorator
 */
class Sensor {
protected:
    std::string id_;    ///< Уникальный идентификатор датчика.
    std::string unit_;  ///< Единица измерения сигнала.
    bool healthy_;      ///< Флаг исправности аппаратного канала.
    double lastValue_;  ///< Последнее считанное значение.

public:
    /**
     * @brief Конструктор базового датчика с проверкой инвариантов.
     * @param id Непустой идентификатор датчика.
     * @param unit Непустая строка единицы измерения.
     * @throws std::invalid_argument При пустом идентификаторе или единице измерения.
     */
    Sensor(const std::string& id, const std::string& unit);

    /** @brief Виртуальный деструктор для полиморфного удаления. */
    virtual ~Sensor() = default;

    /** @brief Возвращает идентификатор датчика. @return Ссылка на ID. */
    const std::string& getId() const { return id_; }

    /** @brief Возвращает единицу измерения. @return Ссылка на строку единицы. */
    const std::string& getUnit() const { return unit_; }

    /** @brief Проверяет исправность датчика. @return true, если канал исправен. */
    virtual bool isHealthy() const { return healthy_; }

    /** @brief Устанавливает статус исправности (используется для моделирования отказов). @param status Новый статус. */
    virtual void setHealthy(bool status) { healthy_ = status; }

    /** @brief Возвращает последнее измеренное значение. @return Значение в единицах датчика. */
    virtual double getLastValue() const { return lastValue_; }

    /**
     * @brief Выполняет чтение показания датчика для заданной фазы цикла шага.
     * @param cyclePhase Нормированная фаза цикла шага в диапазоне [0.0; 1.0].
     * @return Измеренное значение.
     * @throws std::invalid_argument При выходе cyclePhase за [0.0; 1.0].
     * @throws std::runtime_error При отказе датчика (isHealthy() == false).
     */
    virtual double readValue(double cyclePhase) = 0;

    /** @brief Возвращает строковый тип датчика ("IMU", "JointEncoder", "FootForce", "EMG"). @return Имя типа. */
    virtual std::string getType() const = 0;

    /** @brief Выводит диагностическую карточку датчика в поток. @param os Поток вывода. */
    virtual void display(std::ostream& os = std::cout) const = 0;
};

/** @brief Инерциальный измерительный модуль (IMU) угла тазобедренного сустава. */
class ImuSensor : public Sensor {
private:
    double amplitudeDeg_;   ///< Амплитуда колебания бедра, град.
    double noiseOffsetDeg_; ///< Систематическое смещение/дрейф нуля, град.

public:
    /**
     * @brief Создаёт датчик IMU тазобедренного сустава.
     * @param id Идентификатор датчика.
     * @param amplitudeDeg Амплитуда угла в диапазоне (0; 60] град.
     * @param noiseOffsetDeg Постоянный дрейф нуля, град.
     * @throws std::invalid_argument При некорректной амплитуде.
     */
    ImuSensor(const std::string& id, double amplitudeDeg = 18.0, double noiseOffsetDeg = 0.0);

    /** @copydoc Sensor::readValue */
    double readValue(double cyclePhase) override;
    /** @copydoc Sensor::getType */
    std::string getType() const override { return "IMU"; }
    /** @copydoc Sensor::display */
    void display(std::ostream& os = std::cout) const override;
};

/** @brief Энкодер угла и угловой скорости коленного сустава. */
class JointEncoderSensor : public Sensor {
private:
    double maxFlexionDeg_;         ///< Пиковый угол сгибания колена в фазе переноса, град.
    double lastVelocityDegPerSec_; ///< Вычисленная угловая скорость, град/с.

public:
    /**
     * @brief Создаёт энкодер коленного сустава.
     * @param id Идентификатор энкодера.
     * @param maxFlexionDeg Максимальное сгибание в диапазоне (0; 90] град.
     * @throws std::invalid_argument При некорректном диапазоне сгибания.
     */
    JointEncoderSensor(const std::string& id, double maxFlexionDeg = 58.0);

    /** @copydoc Sensor::readValue */
    double readValue(double cyclePhase) override;
    /** @brief Возвращает последнюю вычисленную угловую скорость колена, град/с. @return Скорость, град/с. */
    double getLastVelocity() const { return lastVelocityDegPerSec_; }
    /** @copydoc Sensor::getType */
    std::string getType() const override { return "JointEncoder"; }
    /** @copydoc Sensor::display */
    void display(std::ostream& os = std::cout) const override;
};

/** @brief Тензорезистивный датчик нормальной нагрузки стопы (FSR). */
class FootForceSensor : public Sensor {
private:
    double bodyWeightFactor_; ///< Масштабный коэффициент веса пользователя.

public:
    /**
     * @brief Создаёт датчик нагрузки стопы.
     * @param id Идентификатор датчика.
     * @param bodyWeightFactor Коэффициент веса тела в диапазоне (0; 2.0].
     * @throws std::invalid_argument При некорректном коэффициенте.
     */
    FootForceSensor(const std::string& id, double bodyWeightFactor = 1.0);

    /** @copydoc Sensor::readValue */
    double readValue(double cyclePhase) override;
    /** @copydoc Sensor::getType */
    std::string getType() const override { return "FootForce"; }
    /** @copydoc Sensor::display */
    void display(std::ostream& os = std::cout) const override;
};

/** @brief Датчик поверхностной электромиографии (ЭМГ) четырёхглавой мышцы бедра. */
class EmgSensor : public Sensor {
private:
    double baseActivation_; ///< Базовый коэффициент мышечной активации, [0..1].

public:
    /**
     * @brief Создаёт датчик поверхностной ЭМГ.
     * @param id Идентификатор датчика.
     * @param baseActivation Коэффициент активации в диапазоне [0.0; 1.0].
     * @throws std::invalid_argument При выходе за [0.0; 1.0].
     */
    EmgSensor(const std::string& id, double baseActivation = 0.65);

    /** @copydoc Sensor::readValue */
    double readValue(double cyclePhase) override;
    /** @copydoc Sensor::getType */
    std::string getType() const override { return "EMG"; }
    /** @copydoc Sensor::display */
    void display(std::ostream& os = std::cout) const override;
};

} // namespace kontur

#endif // KONTUR_SENSOR_H
