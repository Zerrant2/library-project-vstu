# РУКОВОДСТВО ПРОГРАММИСТА
*(в соответствии с ГОСТ 19.504–79 ЕСПД)*

**Программный продукт:** Модуль «Контур-МК» (`KonturMotionCore`), версия 2.1.0.

## 1. Архитектура и состав модулей
Проект построен по принципам SOLID с использованием четырёх паттернов проектирования GoF всех трёх категорий:
- **Meyers Singleton (`ExoskeletonController`)** — единый потокобезопасный экземпляр контроллера; метод `reset()` обеспечивает изоляцию модульных тестов.
- **Factory Method (`SensorFactory`)** — централизованное создание `ImuSensor`, `JointEncoderSensor`, `FootForceSensor`, `EmgSensor`.
- **Strategy (`MotionStrategy`)** — семейство сменных алгоритмов планирования траектории и импедансного управления (`LevelWalkingStrategy`, `StairClimbStrategy`, `SitToStandStrategy`, `AdaptiveEmgStrategy`).
- **Decorator (`SensorFilterDecorator`)** — компонуемые фильтры предобработки сигналов (`LowPassFilterDecorator`, `SpikeClampDecorator`, `CalibrationOffsetDecorator`) + функция `unwrapSensor()` для доступа к внутренним методам энкодера.

## 2. Сборка и тестирование
### Сборка CMake
```powershell
cmake -B build -S .
cmake --build build
```
### Сборка GCC + Google Test + покрытие gcov
```powershell
g++ -std=c++17 -Wall -Wextra --coverage -O0 -I include -I ../third_party/googletest/googletest/include -I ../third_party/googletest/googletest src/Sensor.cpp src/SensorFactory.cpp src/MotionStrategy.cpp src/SensorFilterDecorator.cpp src/GaitClassifier.cpp src/SafetyMonitor.cpp src/ExoskeletonController.cpp tests/kontur_tests.cpp ../third_party/googletest/googletest/src/gtest-all.cc ../third_party/googletest/googletest/src/gtest_main.cc -o build/kontur_tests_final.exe
.\build\kontur_tests_final.exe
```

## 3. Расширение функциональности (принцип OCP)
- **Добавление новой стратегии движения:** унаследуйтесь от `MotionStrategy`, реализуйте `getName()` и `computeControl(...)` и передайте экземпляр в `ExoskeletonController::getInstance().setMotionStrategy(...)`. Изменение `ExoskeletonController` не требуется.
- **Добавление нового фильтра датчика:** унаследуйтесь от `SensorFilterDecorator`, переопределите `readValue(double)` и `display(std::ostream&)`.
- **Добавление нового типа датчика:** унаследуйтесь от `Sensor`, добавьте элемент в `SensorType` и ветку в `SensorFactory::create(...)`.

## 4. Генерация API-документации
```powershell
doxygen Doxyfile
```
Сгенерированный HTML-справочник размещается в `docs/api/html/index.html`.
