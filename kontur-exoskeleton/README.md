# Модуль «Контур-МК» (`KonturMotionCore`, v2.1.0)

**Проектирование архитектуры и разработка интеллектуального алгоритма движения экзоскелета нижних конечностей**  
Курсовая (семестровая) работа по дисциплине «Программная инженерия» (ВолгГТУ, ФЭВТ, каф. САПРиПК, гр. САПР-2.4, студент Калюжный А.О., руководитель ст. преп. Борзин Р.Ю.).

## Назначение и возможности
`KonturMotionCore` реализует ключевой программный модуль программно-алгоритмического комплекса экзоскелета нижних конечностей **«Контур»**:
- **Полиморфная подсистема сенсорики** (`ImuSensor`, `JointEncoderSensor`, `FootForceSensor`, `EmgSensor`) с порождающей фабрикой `SensorFactory` (**Factory Method**);
- **Конвейер цифровой фильтрации сигналов** (**Decorator**: `LowPassFilterDecorator`, `SpikeClampDecorator`, `CalibrationOffsetDecorator`) с прозрачной распаковкой (`unwrapSensor`);
- **Интеллектуальный классификатор фаз цикла шага** `GaitClassifier` (взвешенный k-NN по 4D-вектору `[hipDeg, kneeDeg, kneeVel, footLoad]`, фазы `loading`, `stance`, `pre_swing`, `swing`);
- **Сменные алгоритмы управления движением** (**Strategy**: `LevelWalkingStrategy`, `StairClimbStrategy`, `SitToStandStrategy`, `AdaptiveEmgStrategy`);
- **Монитор биомеханической безопасности** `SafetyMonitor` (ограничение моментов и аварийный останов `SafeStop` при выходе углов/скорости/достоверности за безопасный коридор);
- **Единый диспетчер управления** `ExoskeletonController::getInstance()` (**Meyers Singleton**), расчёт прямой 2-звенной кинематики стопы и экспорт телеметрии в CSV.

## Сборка и запуск (Windows / MinGW-w64 GCC C++17)
```powershell
cd kontur-exoskeleton
g++ -std=c++17 -Wall -Wextra -I include src/Sensor.cpp src/SensorFactory.cpp src/MotionStrategy.cpp src/SensorFilterDecorator.cpp src/GaitClassifier.cpp src/SafetyMonitor.cpp src/ExoskeletonController.cpp src/main.cpp -o build/kontur_sim.exe
.\build\kontur_sim.exe
```

## Запуск модульных тестов (Google Test — 28/28 PASSED, gcov 96.28 %)
```powershell
.\build\kontur_tests_final.exe
```

## Документация
- [Описание программы (ГОСТ 19.402–78)](docs/program_description.md)
- [Руководство пользователя (ГОСТ 19.505–79)](docs/user_guide.md)
- [Руководство программиста (ГОСТ 19.504–79)](docs/programmer_guide.md)
- `Doxyfile` + HTML-справочник API (`docs/api/html/index.html`)
- Комплект UML-диаграмм, схем алгоритмов и графиков телеметрии (`docs/diagrams/`)
