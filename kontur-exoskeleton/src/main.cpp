#include "ExoskeletonController.h"
#include "MotionStrategy.h"
#include "SensorFactory.h"
#include "SensorFilterDecorator.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace kontur;

namespace {

void clearLine() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void printMenu() {
    std::cout << "\n===== Модуль «Контур-МК» (v2.0 — GoF Patterns) =====\n"
              << "1. Подключить комплект датчиков (SensorFactory + Decorator фильтры)\n"
              << "2. Выбрать стратегию движения (MotionStrategy)\n"
              << "3. Выполнить симуляцию цикла шага (60 кадров)\n"
              << "4. Показать ключевые кадры телеметрии\n"
              << "5. Проверить аварийный останов (SafeStop) / Сброс аварии\n"
              << "6. Экспортировать телеметрию в CSV\n"
              << "7. Вывести сводку состояния модуля\n"
              << "0. Выход\n"
              << "Выберите пункт меню: ";
}

} // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    ExoskeletonController& controller = ExoskeletonController::getInstance();
    int choice = -1;

    while (true) {
        printMenu();
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            clearLine();
            std::cout << "Ошибка ввода.\n";
            continue;
        }
        clearLine();

        if (choice == 0) {
            std::cout << "Завершение работы модуля «Контур-МК».\n";
            break;
        }

        try {
            switch (choice) {
                case 1: {
                    controller.reset();
                    auto imu = SensorFactory::createFromTypeName("imu", "IMU-HIP-01", 18.0, 2.0);
                    imu = std::make_shared<CalibrationOffsetDecorator>(imu, -2.0);
                    imu = std::make_shared<LowPassFilterDecorator>(imu, 0.70);

                    auto enc = SensorFactory::createFromTypeName("encoder", "ENC-KNEE-01", 58.0);
                    enc = std::make_shared<SpikeClampDecorator>(enc, 20.0);

                    auto fsr = SensorFactory::createFromTypeName("foot_force", "FSR-FOOT-01", 1.0);
                    auto emg = SensorFactory::createFromTypeName("emg", "EMG-QUAD-01", 0.75);
                    emg = std::make_shared<LowPassFilterDecorator>(emg, 0.55);

                    controller.addSensor(imu);
                    controller.addSensor(enc);
                    controller.addSensor(fsr);
                    controller.addSensor(emg);
                    std::cout << "Подключены 4 датчика (IMU+Калибровка+ФНЧ, Энкодер+Антивыброс, FSR, ЭМГ+ФНЧ).\n";
                    break;
                }
                case 2: {
                    std::cout << "Стратегия (1 — LevelWalking, 2 — StairClimb, 3 — SitToStand, 4 — AdaptiveEMG): ";
                    int st = 1;
                    if (!(std::cin >> st)) {
                        std::cin.clear();
                        clearLine();
                        throw std::invalid_argument("Ожидалось число 1..4");
                    }
                    clearLine();
                    if (st == 1) controller.setMotionStrategy(std::make_unique<LevelWalkingStrategy>());
                    else if (st == 2) controller.setMotionStrategy(std::make_unique<StairClimbStrategy>());
                    else if (st == 3) controller.setMotionStrategy(std::make_unique<SitToStandStrategy>());
                    else if (st == 4) controller.setMotionStrategy(std::make_unique<AdaptiveEmgStrategy>(0.85));
                    else throw std::invalid_argument("Неизвестный номер стратегии");
                    std::cout << "Установлена стратегия: " << controller.getMotionStrategyName() << "\n";
                    break;
                }
                case 3: {
                    auto frames = controller.runGaitCycle(60, 1.2);
                    std::cout << "Симуляция (" << controller.getMotionStrategyName()
                              << ") завершена. Обработано кадров: " << frames.size() << "\n";
                    break;
                }
                case 4: {
                    const auto& h = controller.getHistory();
                    if (h.empty()) {
                        std::cout << "Телеметрия пуста.\n";
                        break;
                    }
                    std::cout << std::fixed << std::setprecision(1);
                    for (std::size_t i = 0; i < h.size(); i += 10) {
                        const auto& f = h[i];
                        std::cout << "Кадр #" << std::setw(2) << f.stepIndex
                                  << " | t=" << f.timeSec << "с"
                                  << " | Бедро=" << f.hipDeg << "°"
                                  << " | Колено=" << f.kneeDeg << "°"
                                  << " | ЭМГ=" << std::setprecision(2) << f.emgLevel << std::setprecision(1)
                                  << " | Фаза=" << gaitPhaseToString(f.predictedPhase)
                                  << " | Момент=" << f.hipTorqueNm << "/" << f.kneeTorqueNm << " Н*м\n";
                    }
                    break;
                }
                case 5: {
                    if (!controller.getSafetyMonitor().isEmergencyStop()) {
                        TelemetryFrame bad;
                        bad.hipDeg = 52.0;
                        bad.kneeDeg = 15.0;
                        bad.confidence = 0.95;
                        controller.getSafetyMonitor().validateAndClamp(bad);
                        std::cout << "SafeStop активирован: " << bad.safetyReason << "\n";
                    } else {
                        controller.getSafetyMonitor().resetEmergencyStop();
                        std::cout << "Аварийный останов (SafeStop) сброшен.\n";
                    }
                    break;
                }
                case 6: {
                    std::string path;
                    std::cout << "Имя CSV-файла: ";
                    std::getline(std::cin, path);
                    controller.exportCsv(path);
                    std::cout << "Телеметрия сохранена в " << path << "\n";
                    break;
                }
                case 7:
                    controller.displaySummary(std::cout);
                    break;
                default:
                    std::cout << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& ex) {
            std::cout << "Ошибка: " << ex.what() << "\n";
        }
    }

    return 0;
}
