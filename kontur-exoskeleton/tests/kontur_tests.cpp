#include "ExoskeletonController.h"
#include "GaitClassifier.h"
#include "SafetyMonitor.h"
#include "Sensor.h"
#include <cmath>
#include <fstream>
#include <gtest/gtest.h>
#include <memory>
#include <sstream>

using namespace kontur;

TEST(SensorTest, ImuValidReadingAndDisplay) {
    ImuSensor imu("IMU-01", 18.0, 0.0);
    EXPECT_EQ(imu.getId(), "IMU-01");
    EXPECT_EQ(imu.getType(), "IMU");
    EXPECT_TRUE(imu.isHealthy());
    double v0 = imu.readValue(0.0);
    EXPECT_NEAR(v0, 21.0, 0.1);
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

    ImuSensor imu("IMU-1");
    EXPECT_THROW(imu.readValue(-0.1), std::invalid_argument);
    EXPECT_THROW(imu.readValue(1.1), std::invalid_argument);
}

TEST(SensorTest, UnhealthySensorThrowsRuntimeError) {
    ImuSensor imu("IMU-FAULT");
    imu.setHealthy(false);
    EXPECT_FALSE(imu.isHealthy());
    EXPECT_THROW(imu.readValue(0.2), std::runtime_error);

    JointEncoderSensor enc("ENC-FAULT");
    enc.setHealthy(false);
    EXPECT_THROW(enc.readValue(0.2), std::runtime_error);

    FootForceSensor fsr("FSR-FAULT");
    fsr.setHealthy(false);
    EXPECT_THROW(fsr.readValue(0.2), std::runtime_error);
}

TEST(SensorTest, JointEncoderAndFootForceWaveforms) {
    JointEncoderSensor enc("ENC-KNEE", 58.0);
    double kneeSwing = enc.readValue(0.72);
    EXPECT_GT(kneeSwing, 55.0);
    EXPECT_LT(kneeSwing, 68.0);
    std::ostringstream oss;
    enc.display(oss);
    EXPECT_NE(oss.str().find("ENC-KNEE"), std::string::npos);

    FootForceSensor fsr("FSR-01", 1.0);
    EXPECT_GT(fsr.readValue(0.30), 0.90);
    EXPECT_LT(fsr.readValue(0.80), 0.10);
    fsr.display(oss);
    EXPECT_NE(oss.str().find("FSR-01"), std::string::npos);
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
    EXPECT_THROW(GaitClassifier(-2), std::invalid_argument);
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
    f.hipTorqueNm = 120.0;   // above 65 Nm limit -> clamped
    f.kneeTorqueNm = -90.0;  // below -55 Nm limit -> clamped

    EXPECT_TRUE(sm.validateAndClamp(f));
    EXPECT_DOUBLE_EQ(f.hipTorqueNm, 65.0);
    EXPECT_DOUBLE_EQ(f.kneeTorqueNm, -55.0);
    EXPECT_FALSE(sm.isEmergencyStop());
}

TEST(SafetyMonitorTest, HipAngleViolationTriggersSafeStop) {
    SafetyMonitor sm;
    TelemetryFrame f;
    f.hipDeg = 50.0; // > 45 deg
    f.kneeDeg = 10.0;
    f.confidence = 0.90;
    f.hipTorqueNm = 20.0;

    EXPECT_FALSE(sm.validateAndClamp(f));
    EXPECT_TRUE(sm.isEmergencyStop());
    EXPECT_DOUBLE_EQ(f.hipTorqueNm, 0.0);
    EXPECT_DOUBLE_EQ(f.kneeTorqueNm, 0.0);
}

TEST(SafetyMonitorTest, KneeAngleVelocityAndLowConfidenceTriggerSafeStop) {
    SafetyMonitor sm;
    TelemetryFrame f1;
    f1.kneeDeg = 80.0;
    f1.confidence = 0.9;
    EXPECT_FALSE(sm.validateAndClamp(f1));
    sm.resetEmergencyStop();
    EXPECT_FALSE(sm.isEmergencyStop());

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
    ExoskeletonController ctrl;

    void SetUp() override {
        ctrl.addSensor(std::make_shared<ImuSensor>("IMU-HIP-01", 18.0, 0.0));
        ctrl.addSensor(std::make_shared<JointEncoderSensor>("ENC-KNEE-01", 58.0));
        ctrl.addSensor(std::make_shared<FootForceSensor>("FSR-FOOT-01", 1.0));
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
    // Длина ноги 0.43 + 0.41 = 0.84 м; footY_m должен быть в [-0.85; -0.45] м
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
    const std::string csvPath = "build/test_kontur_v1.csv";
    ASSERT_NO_THROW(ctrl.exportCsv(csvPath));

    std::ifstream in(csvPath);
    ASSERT_TRUE(in.is_open());
    std::string header;
    std::getline(in, header);
    EXPECT_NE(header.find("hip_tau_nm"), std::string::npos);

    std::ostringstream oss;
    ctrl.displaySummary(oss);
    EXPECT_NE(oss.str().find("Кадров телеметрии: 60"), std::string::npos);
}

TEST_F(KonturFixture, FaultySensorOffsetTriggersSafeStopMidCycle) {
    ExoskeletonController badCtrl;
    badCtrl.addSensor(std::make_shared<ImuSensor>("IMU-DRIFT", 18.0, 30.0)); // +30 deg drift -> > 45 deg!
    badCtrl.addSensor(std::make_shared<JointEncoderSensor>("ENC-1", 58.0));
    badCtrl.addSensor(std::make_shared<FootForceSensor>("FSR-1", 1.0));

    auto frames = badCtrl.runGaitCycle(60, 1.2);
    EXPECT_TRUE(badCtrl.getSafetyMonitor().isEmergencyStop());
    EXPECT_LT(frames.size(), 60u);
    EXPECT_FALSE(frames.back().safetyOk);
}

TEST_F(KonturFixture, InvalidArgumentsThrowExceptions) {
    EXPECT_THROW(ctrl.addSensor(nullptr), std::invalid_argument);
    EXPECT_THROW(ctrl.runGaitCycle(0, 1.2), std::invalid_argument);
    EXPECT_THROW(ctrl.runGaitCycle(60, -1.0), std::invalid_argument);
    ctrl.clearHistory();
    EXPECT_THROW(ctrl.exportCsv("build/empty.csv"), std::runtime_error);
}

TEST(ControllerBoundaryTest, InvalidLinkLengthsOrNoSensorsThrow) {
    EXPECT_THROW(ExoskeletonController(0.05, 0.41), std::invalid_argument);
    EXPECT_THROW(ExoskeletonController(0.43, 0.05), std::invalid_argument);
    ExoskeletonController emptyCtrl;
    EXPECT_THROW(emptyCtrl.runGaitCycle(60, 1.2), std::runtime_error);
}

TEST(ControllerBoundaryTest, ExportToInvalidDirectoryThrows) {
    ExoskeletonController c;
    c.addSensor(std::make_shared<ImuSensor>("IMU-1"));
    c.addSensor(std::make_shared<JointEncoderSensor>("ENC-1"));
    c.addSensor(std::make_shared<FootForceSensor>("FSR-1"));
    c.runGaitCycle(10, 1.0);
    EXPECT_THROW(c.exportCsv("nonexistent_dir_xyz/file.csv"), std::runtime_error);
}
