#include "SensorFactory.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace kontur {

std::shared_ptr<Sensor> SensorFactory::create(SensorType type,
                                              const std::string& id,
                                              double primaryParam,
                                              double secondaryParam) {
    switch (type) {
        case SensorType::IMU: {
            double amp = (primaryParam > 0.0) ? primaryParam : 18.0;
            return std::make_shared<ImuSensor>(id, amp, secondaryParam);
        }
        case SensorType::JointEncoder: {
            double maxFlex = (primaryParam > 0.0) ? primaryParam : 58.0;
            return std::make_shared<JointEncoderSensor>(id, maxFlex);
        }
        case SensorType::FootForce: {
            double factor = (primaryParam > 0.0) ? primaryParam : 1.0;
            return std::make_shared<FootForceSensor>(id, factor);
        }
        case SensorType::EMG: {
            double act = (primaryParam > 0.0) ? primaryParam : 0.65;
            return std::make_shared<EmgSensor>(id, act);
        }
    }
    throw std::invalid_argument("Неизвестный тип датчика в SensorFactory");
}

std::shared_ptr<Sensor> SensorFactory::createFromTypeName(const std::string& typeName,
                                                          const std::string& id,
                                                          double primaryParam,
                                                          double secondaryParam) {
    std::string lower = typeName;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    if (lower == "imu") {
        return create(SensorType::IMU, id, primaryParam, secondaryParam);
    }
    if (lower == "encoder" || lower == "jointencoder") {
        return create(SensorType::JointEncoder, id, primaryParam, secondaryParam);
    }
    if (lower == "foot_force" || lower == "footforce" || lower == "fsr") {
        return create(SensorType::FootForce, id, primaryParam, secondaryParam);
    }
    if (lower == "emg") {
        return create(SensorType::EMG, id, primaryParam, secondaryParam);
    }
    throw std::invalid_argument("Неподдерживаемое имя типа датчика: " + typeName);
}

} // namespace kontur
