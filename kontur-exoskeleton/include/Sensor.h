#ifndef KONTUR_SENSOR_H
#define KONTUR_SENSOR_H

#include <iostream>
#include <stdexcept>
#include <string>

namespace kontur {

class Sensor {
protected:
    std::string id_;
    std::string unit_;
    bool healthy_;
    double lastValue_;

public:
    Sensor(const std::string& id, const std::string& unit);
    virtual ~Sensor() = default;

    const std::string& getId() const { return id_; }
    const std::string& getUnit() const { return unit_; }
    virtual bool isHealthy() const { return healthy_; }
    virtual void setHealthy(bool status) { healthy_ = status; }
    virtual double getLastValue() const { return lastValue_; }

    virtual double readValue(double cyclePhase) = 0;
    virtual std::string getType() const = 0;
    virtual void display(std::ostream& os = std::cout) const = 0;
};

class ImuSensor : public Sensor {
private:
    double amplitudeDeg_;
    double noiseOffsetDeg_;

public:
    ImuSensor(const std::string& id, double amplitudeDeg = 18.0, double noiseOffsetDeg = 0.0);
    double readValue(double cyclePhase) override;
    std::string getType() const override { return "IMU"; }
    void display(std::ostream& os = std::cout) const override;
};

class JointEncoderSensor : public Sensor {
private:
    double maxFlexionDeg_;
    double lastVelocityDegPerSec_;

public:
    JointEncoderSensor(const std::string& id, double maxFlexionDeg = 58.0);
    double readValue(double cyclePhase) override;
    double getLastVelocity() const { return lastVelocityDegPerSec_; }
    std::string getType() const override { return "JointEncoder"; }
    void display(std::ostream& os = std::cout) const override;
};

class FootForceSensor : public Sensor {
private:
    double bodyWeightFactor_;

public:
    FootForceSensor(const std::string& id, double bodyWeightFactor = 1.0);
    double readValue(double cyclePhase) override;
    std::string getType() const override { return "FootForce"; }
    void display(std::ostream& os = std::cout) const override;
};

class EmgSensor : public Sensor {
private:
    double baseActivation_;

public:
    EmgSensor(const std::string& id, double baseActivation = 0.65);
    double readValue(double cyclePhase) override;
    std::string getType() const override { return "EMG"; }
    void display(std::ostream& os = std::cout) const override;
};

} // namespace kontur

#endif // KONTUR_SENSOR_H
