/**
 * @file SensorFactory.h
 * @brief Порождающий паттерн Factory Method для инстанцирования датчиков экзоскелета.
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-07
 * @version 2.1.0
 */

#ifndef KONTUR_SENSOR_FACTORY_H
#define KONTUR_SENSOR_FACTORY_H

#include "Sensor.h"
#include <memory>
#include <string>

namespace kontur {

/** @brief Перечисление поддерживаемых типов сенсоров экзоскелета. */
enum class SensorType {
    IMU,          ///< Инерциальный модуль бедра.
    JointEncoder, ///< Энкодер коленного сустава.
    FootForce,    ///< Датчик реакции опоры стопы (FSR).
    EMG           ///< Датчик поверхностной электромиографии.
};

/**
 * @brief Фабрика датчиков экзоскелета (порождающий паттерн Factory Method).
 *
 * Инкапсулирует создание полиморфных объектов Sensor и изолирует контроллер
 * и пользовательский интерфейс от конкретных конструкторов драйверов.
 * @see Sensor, SensorFilterDecorator
 */
class SensorFactory {
public:
    /**
     * @brief Создаёт датчик по перечислению SensorType.
     * @param type Тип создаваемого датчика.
     * @param id Уникальный идентификатор датчика.
     * @param primaryParam Основной калибровочный параметр (0 — значение по умолчанию).
     * @param secondaryParam Дополнительный параметр (например, дрейф нуля для IMU).
     * @return Умный указатель std::shared_ptr<Sensor>.
     * @throws std::invalid_argument При неизвестном типе или некорректных параметрах.
     */
    static std::shared_ptr<Sensor> create(SensorType type,
                                          const std::string& id,
                                          double primaryParam = 0.0,
                                          double secondaryParam = 0.0);

    /**
     * @brief Создаёт датчик по строковому имени ("imu", "encoder", "fsr", "emg").
     * @param typeName Регистронезависимое имя типа датчика.
     * @param id Идентификатор датчика.
     * @param primaryParam Основной параметр.
     * @param secondaryParam Дополнительный параметр.
     * @return Умный указатель std::shared_ptr<Sensor>.
     * @throws std::invalid_argument При неподдерживаемом имени типа.
     */
    static std::shared_ptr<Sensor> createFromTypeName(const std::string& typeName,
                                                      const std::string& id,
                                                      double primaryParam = 0.0,
                                                      double secondaryParam = 0.0);
};

} // namespace kontur

#endif // KONTUR_SENSOR_FACTORY_H
