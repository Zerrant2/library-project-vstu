#ifndef KONTUR_SENSOR_FILTER_DECORATOR_H
#define KONTUR_SENSOR_FILTER_DECORATOR_H

#include "Sensor.h"
#include <memory>
#include <string>

namespace kontur {

class SensorFilterDecorator : public Sensor {
protected:
    std::shared_ptr<Sensor> wrapped_;

public:
    explicit SensorFilterDecorator(std::shared_ptr<Sensor> wrapped);

    const std::shared_ptr<Sensor>& getWrapped() const { return wrapped_; }

    bool isHealthy() const override { return wrapped_->isHealthy(); }
    void setHealthy(bool status) override { wrapped_->setHealthy(status); }
    std::string getType() const override { return wrapped_->getType(); }
    void display(std::ostream& os = std::cout) const override;
};

class LowPassFilterDecorator : public SensorFilterDecorator {
private:
    double alpha_;
    bool initialized_;
    double filtered_;

public:
    LowPassFilterDecorator(std::shared_ptr<Sensor> wrapped, double alpha = 0.45);
    double readValue(double cyclePhase) override;
    void display(std::ostream& os = std::cout) const override;
};

class SpikeClampDecorator : public SensorFilterDecorator {
private:
    double maxStepDelta_;
    bool initialized_;
    double prevOutput_;

public:
    SpikeClampDecorator(std::shared_ptr<Sensor> wrapped, double maxStepDelta = 15.0);
    double readValue(double cyclePhase) override;
    void display(std::ostream& os = std::cout) const override;
};

class CalibrationOffsetDecorator : public SensorFilterDecorator {
private:
    double offset_;

public:
    CalibrationOffsetDecorator(std::shared_ptr<Sensor> wrapped, double offset);
    double readValue(double cyclePhase) override;
    void display(std::ostream& os = std::cout) const override;
};

std::shared_ptr<Sensor> unwrapSensor(std::shared_ptr<Sensor> sensor);

} // namespace kontur

#endif // KONTUR_SENSOR_FILTER_DECORATOR_H
