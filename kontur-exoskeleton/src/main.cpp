#include "ExoskeletonController.h"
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
    std::cout << "\n===== Модуль «Контур-МК» (v1.0 — базовое ООП) =====\n"
              << "1. Подключить стандартный комплект датчиков (IMU, Энкодер, Стопа)\n"
              << "2. Выполнить симуляцию цикла шага (60 кадров)\n"
              << "3. Показать ключевые кадры телеметрии\n"
              << "4. Сымитировать аварию (превышение угла) и проверить SafeStop\n"
              << "5. Сбросить аварийный останов (SafeStop)\n"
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

    ExoskeletonController controller;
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
                case 1:
                    controller.addSensor(std::make_shared<ImuSensor>("IMU-HIP-01", 18.0, 0.5));
                    controller.addSensor(std::make_shared<JointEncoderSensor>("ENC-KNEE-01", 58.0));
                    controller.addSensor(std::make_shared<FootForceSensor>("FSR-FOOT-01", 1.0));
                    std::cout << "Комплект из 3 датчиков успешно подключён.\n";
                    break;
                case 2: {
                    auto frames = controller.runGaitCycle(60, 1.2);
                    std::cout << "Симуляция завершена. Обработано кадров: " << frames.size() << "\n";
                    break;
                }
                case 3: {
                    const auto& h = controller.getHistory();
                    if (h.empty()) {
                        std::cout << "Телеметрия пуста. Сначала запустите симуляцию.\n";
                        break;
                    }
                    std::cout << std::fixed << std::setprecision(1);
                    for (std::size_t i = 0; i < h.size(); i += 10) {
                        const auto& f = h[i];
                        std::cout << "Кадр #" << std::setw(2) << f.stepIndex
                                  << " | t=" << f.timeSec << "с"
                                  << " | Бедро=" << f.hipDeg << "°"
                                  << " | Колено=" << f.kneeDeg << "°"
                                  << " | Фаза=" << gaitPhaseToString(f.predictedPhase)
                                  << " (" << static_cast<int>(f.confidence * 100) << "%)"
                                  << " | Момент=" << f.hipTorqueNm << "/" << f.kneeTorqueNm << " Н*м\n";
                    }
                    break;
                }
                case 4: {
                    TelemetryFrame bad;
                    bad.hipDeg = 55.0; // > 45 deg limit!
                    bad.kneeDeg = 20.0;
                    bad.confidence = 0.95;
                    controller.getSafetyMonitor().validateAndClamp(bad);
                    std::cout << "Сработала защита: " << bad.safetyReason << "\n";
                    break;
                }
                case 5:
                    controller.getSafetyMonitor().resetEmergencyStop();
                    std::cout << "Аварийный останов (SafeStop) сброшен.\n";
                    break;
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
