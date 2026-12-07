#include "ExoskeletonController.h"
#include "GaitClassifier.h"
#include "MotionStrategy.h"
#include "SafetyMonitor.h"
#include "Sensor.h"
#include "SensorFactory.h"
#include "SensorFilterDecorator.h"
#include <cmath>
#include <fstream>
#include <gtest/gtest.h>
#include <memory>
#include <sstream>

using namespace kontur;

// ==================== Базовые и регрессионные тесты (18 шт.) ====================

TEST(SensorTest, ImuValidReadingAndDisplay) {
    ImuSensor imu("IMU-01", 18.0, 0.0);
    EXPECT_EQ(imu.getId(), "IMU-01");
    EXPECT_EQ(imu.getType(), "IMU");
    EXPECT_TRUE(imu.isHealthy());
    EXPECT_NEAR(imu.readValue(0.0), 21.0, 0.1);
    std::ostringstream oss;
    imu.display(oss);
    EXPECT_NE(oss.str().find("IMU-01"), std::string::npos);
}

TEST(SensorTest, InvalidConstructorAndPhaseThrow) {
    EXPECT_THROW(ImuSensor("", 18.0), std::invalid_argument);
    EXPECT_THROW(ImuSensor("IMU-1", 0.0), std::invalid_argument);
    EXPECT_THROW(ImuSensor("IMU-1", 70.0), std::invalid_argument);
    EXPECT_THROW(JointEncoderSensor("ENC-1", -5.0), std::invalid_argument);
    EXPECT_THROW(FootForceSensor("FSR-1", 3.0), std::invalid_argument);
    EXPECT_THROW(EmgSensor("EMG-1", 1.5), std::invalid_argument);

    ImuSensor imu("IMU-1");
    EXPECT_THROW(imu.readValue(-0.1), std::invalid_argument);
    EXPECT_THROW(imu.readValue(1.1), std::invalid_argument);
}

TEST(SensorTest, UnhealthySensorThrowsRuntimeError) {
    ImuSensor imu("IMU-FAULT");
    imu.setHealthy(false);
    EXPECT_THROW(imu.readValue(0.2), std::runtime_error);

    JointEncoderSensor enc("ENC-FAULT");
    enc.setHealthy(false);
    EXPECT_THROW(enc.readValue(0.2), std::runtime_error);

    FootForceSensor fsr("FSR-FAULT");
    fsr.setHealthy(false);
    EXPECT_THROW(fsr.readValue(0.2), std::runtime_error);

    EmgSensor emg("EMG-FAULT");
    emg.setHealthy(false);
    EXPECT_THROW(emg.readValue(0.2), std::runtime_error);
}

TEST(SensorTest, JointEncoderFootForceAndEmgWaveforms) {
    JointEncoderSensor enc("ENC-KNEE", 58.0);
    double kneeSwing = enc.readValue(0.72);
    EXPECT_GT(kneeSwing, 55.0);
    std::ostringstream oss;
    enc.display(oss);

    FootForceSensor fsr("FSR-01", 1.0);
    EXPECT_GT(fsr.readValue(0.30), 0.90);
    EXPECT_LT(fsr.readValue(0.80), 0.10);
    fsr.display(oss);

    EmgSensor emg("EMG-01", 0.8);
    double eVal = emg.readValue(0.58);
    EXPECT_GT(eVal, 0.40);
    EXPECT_LE(eVal, 1.0);
    emg.display(oss);
    EXPECT_NE(oss.str().find("EMG-01"), std::string::npos);
}

TEST(GaitClassifierTest, RecognizesAllFourBiomechanicalPhases) {
    GaitClassifier clf(3);
    EXPECT_EQ(clf.getK(), 3);
    EXPECT_GE(clf.getPrototypeCount(), 12u);

    auto [p1, c1] = clf.classify(19.0, 14.0, 45.0, 0.60);
    EXPECT_EQ(p1, GaitPhase::Loading);
    EXPECT_GT(c1, 0.60);

    auto [p2, c2] = clf.classify(-4.0, 6.0, -5.0, 0.95);
    EXPECT_EQ(p2, GaitPhase::Stance);
    EXPECT_GT(c2, 0.80);

    auto [p3, c3] = clf.classify(-16.0, 32.0, 155.0, 0.30);
    EXPECT_EQ(p3, GaitPhase::PreSwing);
    EXPECT_GT(c3, 0.60);

    auto [p4, c4] = clf.classify(8.0, 48.0, -110.0, 0.02);
    EXPECT_EQ(p4, GaitPhase::Swing);
    EXPECT_GT(c4, 0.70);
}

TEST(GaitClassifierTest, InvalidKThrowsAndAddPrototypeWorks) {
    EXPECT_THROW(GaitClassifier(0), std::invalid_argument);
    GaitClassifier clf(3);
    auto before = clf.getPrototypeCount();
    clf.addPrototype({15.0, 10.0, 20.0, 0.55, GaitPhase::Loading});
    EXPECT_EQ(clf.getPrototypeCount(), before + 1);
    EXPECT_EQ(gaitPhaseToString(GaitPhase::PreSwing), "pre_swing");
}

TEST(SafetyMonitorTest, ClampsTorquesWithinSafeEnvelope) {
    SafetyMonitor sm;
    TelemetryFrame f;
    f.hipDeg = 15.0;
    f.kneeDeg = 30.0;
    f.kneeVelDegPerSec = 100.0;
    f.confidence = 0.90;
    f.hipTorqueNm = 120.0;
    f.kneeTorqueNm = -90.0;

    EXPECT_TRUE(sm.validateAndClamp(f));
    EXPECT_DOUBLE_EQ(f.hipTorqueNm, 65.0);
    EXPECT_DOUBLE_EQ(f.kneeTorqueNm, -55.0);
}

TEST(SafetyMonitorTest, HipAngleViolationTriggersSafeStop) {
    SafetyMonitor sm;
    TelemetryFrame f;
    f.hipDeg = 50.0;
    f.kneeDeg = 10.0;
    f.confidence = 0.90;
    f.hipTorqueNm = 20.0;

    EXPECT_FALSE(sm.validateAndClamp(f));
    EXPECT_TRUE(sm.isEmergencyStop());
    EXPECT_DOUBLE_EQ(f.hipTorqueNm, 0.0);
}

TEST(SafetyMonitorTest, KneeAngleVelocityAndLowConfidenceTriggerSafeStop) {
    SafetyMonitor sm;
    TelemetryFrame f1;
    f1.kneeDeg = 80.0;
    f1.confidence = 0.9;
    EXPECT_FALSE(sm.validateAndClamp(f1));
    sm.resetEmergencyStop();

    TelemetryFrame f2;
    f2.kneeDeg = 20.0;
    f2.kneeVelDegPerSec = 400.0;
    f2.confidence = 0.9;
    EXPECT_FALSE(sm.validateAndClamp(f2));
    sm.resetEmergencyStop();

    TelemetryFrame f3;
    f3.kneeDeg = 20.0;
    f3.confidence = 0.30;
    EXPECT_FALSE(sm.validateAndClamp(f3));
}

TEST(SafetyMonitorTest, ActiveSafeStopBlocksSubsequentFramesUntilReset) {
    SafetyMonitor sm;
    sm.triggerEmergencyStop("Ручной тест");
    TelemetryFrame valid;
    valid.hipDeg = 10.0;
    valid.kneeDeg = 10.0;
    valid.confidence = 0.95;
    valid.hipTorqueNm = 15.0;

    EXPECT_FALSE(sm.validateAndClamp(valid));
    EXPECT_DOUBLE_EQ(valid.hipTorqueNm, 0.0);

    sm.resetEmergencyStop();
    EXPECT_TRUE(sm.validateAndClamp(valid));
}

class KonturFixture : public ::testing::Test {
protected:
    ExoskeletonController& ctrl = ExoskeletonController::getInstance();

    void SetUp() override {
        ctrl.reset();
        ctrl.addSensor(SensorFactory::create(SensorType::IMU, "IMU-HIP-01", 18.0, 0.0));
        ctrl.addSensor(SensorFactory::create(SensorType::JointEncoder, "ENC-KNEE-01", 58.0));
        ctrl.addSensor(SensorFactory::create(SensorType::FootForce, "FSR-FOOT-01", 1.0));
        ctrl.addSensor(SensorFactory::create(SensorType::EMG, "EMG-QUAD-01", 0.70));
    }

    void TearDown() override {
        ctrl.reset();
    }
};

TEST_F(KonturFixture, Full60FrameGaitCycleCompletesSafely) {
    auto frames = ctrl.runGaitCycle(60, 1.2);
    ASSERT_EQ(frames.size(), 60u);
    EXPECT_FALSE(ctrl.getSafetyMonitor().isEmergencyStop());
    for (const auto& f : frames) {
        EXPECT_TRUE(f.safetyOk);
        EXPECT_GE(f.confidence, 0.50);
    }
}

TEST_F(KonturFixture, ForwardKinematicsProducesPhysiologicalFootHeight) {
    auto frames = ctrl.runGaitCycle(60, 1.2);
    for (const auto& f : frames) {
        EXPECT_LT(f.footY_m, -0.45);
        EXPECT_GT(f.footY_m, -0.85);
    }
}

TEST_F(KonturFixture, CycleCoversAllFourGaitPhases) {
    auto frames = ctrl.runGaitCycle(60, 1.2);
    bool hasLoading = false, hasStance = false, hasPreSwing = false, hasSwing = false;
    for (const auto& f : frames) {
        if (f.predictedPhase == GaitPhase::Loading) hasLoading = true;
        if (f.predictedPhase == GaitPhase::Stance) hasStance = true;
        if (f.predictedPhase == GaitPhase::PreSwing) hasPreSwing = true;
        if (f.predictedPhase == GaitPhase::Swing) hasSwing = true;
    }
    EXPECT_TRUE(hasLoading);
    EXPECT_TRUE(hasStance);
    EXPECT_TRUE(hasPreSwing);
    EXPECT_TRUE(hasSwing);
}

TEST_F(KonturFixture, ExportCsvAndDisplaySummarySucceed) {
    ctrl.runGaitCycle(60, 1.2);
    const std::string csvPath = "build/test_kontur_v2.csv";
    ASSERT_NO_THROW(ctrl.exportCsv(csvPath));

    std::ifstream in(csvPath);
    ASSERT_TRUE(in.is_open());
    std::string header;
    std::getline(in, header);
    EXPECT_NE(header.find("emg"), std::string::npos);

    std::ostringstream oss;
    ctrl.displaySummary(oss);
    EXPECT_NE(oss.str().find("LevelWalking"), std::string::npos);
}

TEST_F(KonturFixture, FaultySensorOffsetTriggersSafeStopMidCycle) {
    ctrl.reset();
    ctrl.addSensor(SensorFactory::create(SensorType::IMU, "IMU-DRIFT", 18.0, 30.0));
    ctrl.addSensor(SensorFactory::create(SensorType::JointEncoder, "ENC-1", 58.0));
    ctrl.addSensor(SensorFactory::create(SensorType::FootForce, "FSR-1", 1.0));

    auto frames = ctrl.runGaitCycle(60, 1.2);
    EXPECT_TRUE(ctrl.getSafetyMonitor().isEmergencyStop());
    EXPECT_LT(frames.size(), 60u);
}

TEST_F(KonturFixture, InvalidArgumentsThrowExceptions) {
    EXPECT_THROW(ctrl.addSensor(nullptr), std::invalid_argument);
    EXPECT_THROW(ctrl.setMotionStrategy(nullptr), std::invalid_argument);
    EXPECT_THROW(ctrl.configureLinkLengths(0.05, 0.41), std::invalid_argument);
    EXPECT_THROW(ctrl.runGaitCycle(0, 1.2), std::invalid_argument);
    EXPECT_THROW(ctrl.runGaitCycle(60, -1.0), std::invalid_argument);
    ctrl.clearHistory();
    EXPECT_THROW(ctrl.exportCsv("build/empty.csv"), std::runtime_error);
}

TEST(ControllerBoundaryTest, NoSensorsAndBadCsvPathThrow) {
    auto& c = ExoskeletonController::getInstance();
    c.reset();
    EXPECT_THROW(c.runGaitCycle(60, 1.2), std::runtime_error);

    c.addSensor(SensorFactory::create(SensorType::IMU, "IMU-1"));
    c.addSensor(SensorFactory::create(SensorType::JointEncoder, "ENC-1"));
    c.addSensor(SensorFactory::create(SensorType::FootForce, "FSR-1"));
    c.runGaitCycle(10, 1.0);
    EXPECT_THROW(c.exportCsv("nonexistent_dir_xyz/file.csv"), std::runtime_error);
    c.reset();
}

TEST_F(KonturFixture, ConfigureLinkLengthsChangesFootKinematics) {
    ctrl.configureLinkLengths(0.45, 0.43);
    auto frames = ctrl.runGaitCycle(10, 1.0);
    ASSERT_EQ(frames.size(), 10u);
    EXPECT_LT(frames[0].footY_m, -0.75);
}

// ==================== Новые тесты паттернов GoF (10 шт.) ====================

TEST(SingletonPatternTest, GetInstanceReturnsIdenticalAddress) {
    auto& c1 = ExoskeletonController::getInstance();
    auto& c2 = ExoskeletonController::getInstance();
    EXPECT_EQ(&c1, &c2);
}

TEST(FactoryPatternTest, CreateAllFourSensorTypesByEnumAndString) {
    auto s1 = SensorFactory::createFromTypeName("IMU", "S-IMU");
    auto s2 = SensorFactory::createFromTypeName("encoder", "S-ENC");
    auto s3 = SensorFactory::createFromTypeName("fsr", "S-FSR");
    auto s4 = SensorFactory::createFromTypeName("emg", "S-EMG");

    EXPECT_EQ(s1->getType(), "IMU");
    EXPECT_EQ(s2->getType(), "JointEncoder");
    EXPECT_EQ(s3->getType(), "FootForce");
    EXPECT_EQ(s4->getType(), "EMG");
}

TEST(FactoryPatternTest, UnknownSensorTypeNameThrows) {
    EXPECT_THROW(SensorFactory::createFromTypeName("lidar", "S-X"), std::invalid_argument);
}

TEST_F(KonturFixture, StrategyStairClimbProducesHigherTargetAngles) {
    ctrl.setMotionStrategy(std::make_unique<StairClimbStrategy>());
    EXPECT_EQ(ctrl.getMotionStrategyName(), "StairClimb");
    auto frames = ctrl.runGaitCycle(60, 1.2);
    ASSERT_EQ(frames.size(), 60u);
    double maxTargetHip = 0.0, maxTargetKnee = 0.0;
    for (const auto& f : frames) {
        maxTargetHip = std::max(maxTargetHip, f.targetHipDeg);
        maxTargetKnee = std::max(maxTargetKnee, f.targetKneeDeg);
    }
    EXPECT_GT(maxTargetHip, 34.0);
    EXPECT_GT(maxTargetKnee, 64.0);
}

TEST_F(KonturFixture, StrategySitToStandExtendsFromFlexedPose) {
    ctrl.setMotionStrategy(std::make_unique<SitToStandStrategy>());
    EXPECT_EQ(ctrl.getMotionStrategyName(), "SitToStand");
    auto frames = ctrl.runGaitCycle(60, 1.5);
    ASSERT_EQ(frames.size(), 60u);
    EXPECT_GT(frames.front().targetKneeDeg, 60.0);
    EXPECT_LT(frames.back().targetKneeDeg, 10.0);
}

TEST_F(KonturFixture, StrategyAdaptiveEmgScalesTorqueWithMuscleActivity) {
    AdaptiveEmgStrategy strat(1.0);
    TelemetryFrame lowEmg, highEmg;
    lowEmg.hipDeg = 10.0;  lowEmg.kneeDeg = 10.0;  lowEmg.emgLevel = 0.1;
    highEmg.hipDeg = 10.0; highEmg.kneeDeg = 10.0; highEmg.emgLevel = 0.9;

    double th1, tk1, tauH1, tauK1;
    double th2, tk2, tauH2, tauK2;
    strat.computeControl(0.0, lowEmg, th1, tk1, tauH1, tauK1);
    strat.computeControl(0.0, highEmg, th2, tk2, tauH2, tauK2);

    EXPECT_GT(std::abs(tauH2), std::abs(tauH1));
    EXPECT_THROW(AdaptiveEmgStrategy(-0.5), std::invalid_argument);
}

TEST(DecoratorPatternTest, LowPassFilterSmoothsStepChange) {
    auto raw = SensorFactory::create(SensorType::IMU, "IMU-LPF", 18.0, 0.0);
    auto lpf = std::make_shared<LowPassFilterDecorator>(raw, 0.30);

    double v0 = lpf->readValue(0.0);   // ~21 deg
    double v1 = lpf->readValue(0.5);   // raw ~ -15 deg, smoothed should stay > 5 deg
    EXPECT_NEAR(v0, 21.0, 0.1);
    EXPECT_GT(v1, 5.0);
    std::ostringstream oss;
    lpf->display(oss);
    EXPECT_NE(oss.str().find("[ФНЧ"), std::string::npos);
}

TEST(DecoratorPatternTest, SpikeClampLimitsSuddenJump) {
    auto raw = SensorFactory::create(SensorType::IMU, "IMU-SPIKE", 18.0, 0.0);
    auto clamp = std::make_shared<SpikeClampDecorator>(raw, 5.0);

    double v0 = clamp->readValue(0.0);
    double v1 = clamp->readValue(0.5); // jump from +21 to -15 clamped to delta = -5 -> +16
    EXPECT_NEAR(v0 - v1, 5.0, 0.05);
    std::ostringstream oss;
    clamp->display(oss);
    EXPECT_NE(oss.str().find("[Антивыброс"), std::string::npos);
}

TEST(DecoratorPatternTest, CalibrationOffsetCompensatesDriftAndUnwrapsInController) {
    auto& ctrl = ExoskeletonController::getInstance();
    ctrl.reset();

    // Датчик IMU имеет дрейф +30 deg (сам по себе вызывает SafeStop!), но декоратор калибровки -30 deg его компенсирует
    auto driftingImu = SensorFactory::create(SensorType::IMU, "IMU-DRIFT", 18.0, 30.0);
    auto calibrated = std::make_shared<CalibrationOffsetDecorator>(driftingImu, -30.0);
    auto filtered = std::make_shared<LowPassFilterDecorator>(calibrated, 0.85);

    auto enc = std::make_shared<SpikeClampDecorator>(
        SensorFactory::create(SensorType::JointEncoder, "ENC-1", 58.0), 25.0);

    ctrl.addSensor(filtered);
    ctrl.addSensor(enc);
    ctrl.addSensor(SensorFactory::create(SensorType::FootForce, "FSR-1", 1.0));
    ctrl.addSensor(SensorFactory::create(SensorType::EMG, "EMG-1", 0.7));

    auto frames = ctrl.runGaitCycle(60, 1.2);
    ASSERT_EQ(frames.size(), 60u);
    EXPECT_FALSE(ctrl.getSafetyMonitor().isEmergencyStop());
    EXPECT_EQ(unwrapSensor(filtered)->getId(), "IMU-DRIFT");

    std::ostringstream oss;
    calibrated->display(oss);
    EXPECT_NE(oss.str().find("[Калибровка"), std::string::npos);
    ctrl.reset();
}

TEST(DecoratorPatternTest, InvalidDecoratorParametersThrow) {
    auto s = SensorFactory::create(SensorType::IMU, "IMU-X");
    EXPECT_THROW(LowPassFilterDecorator(nullptr, 0.5), std::invalid_argument);
    EXPECT_THROW(LowPassFilterDecorator(s, 0.0), std::invalid_argument);
    EXPECT_THROW(LowPassFilterDecorator(s, 1.5), std::invalid_argument);
    EXPECT_THROW(SpikeClampDecorator(s, 0.0), std::invalid_argument);
}
