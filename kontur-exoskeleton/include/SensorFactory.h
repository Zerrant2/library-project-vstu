#ifndef KONTUR_SENSOR_FACTORY_H
#define KONTUR_SENSOR_FACTORY_H

#include "Sensor.h"
#include <memory>
#include <string>

namespace kontur {

enum class SensorType {
    IMU,
    JointEncoder,
    FootForce,
    EMG
};

class SensorFactory {
public:
    static std::shared_ptr<Sensor> create(SensorType type,
                                          const std::string& id,
                                          double primaryParam = 0.0,
                                          double secondaryParam = 0.0);

    static std::shared_ptr<Sensor> createFromTypeName(const std::string& typeName,
                                                      const std::string& id,
                                                      double primaryParam = 0.0,
                                                      double secondaryParam = 0.0);
};

} // namespace kontur

#endif // KONTUR_SENSOR_FACTORY_H
