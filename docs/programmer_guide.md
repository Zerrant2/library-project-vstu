# Руководство программиста — Library Management System

## 1. Назначение и состав программы

Проект **Library Management System** (версия `2.1.0`) представляет собой модульное консольное приложение на **C++17**, реализующее предметную область учёта библиотечного фонда с соблюдением принципов **SOLID** и применением четырёх классических паттернов проектирования **GoF** (порождающих, структурного и поведенческого).

## 2. Архитектура и состав классов

UML-диаграмма классов актуальной архитектуры расположена в `docs/diagrams/class_diagram.png`, диаграмма последовательности сценария выдачи книги — в `docs/diagrams/sequence_diagram.png`, диаграмма вариантов использования — в `docs/diagrams/usecase_diagram.png`.

| Модуль (`.h` / `.cpp`) | Назначение |
| --- | --- |
| `Publication` | Абстрактный базовый класс с валидацией инвариантов и чисто виртуальными методами `display()`, `getType()`, `serialize()`. |
| `Book`, `Magazine` | Конкретные классы изданий, реализующие полиморфное поведение. |
| `Reader` | Модель читателя и учёт списка выданных ему ISBN/ISSN. |
| `Library` | Центральный менеджер каталога и читателей (паттерн **Meyers Singleton**). |
| `PublicationFactory` | Фабрика создания объектов `Publication` по перечислению и строковому типу (**Factory Method**). |
| `SearchStrategy` | Интерфейс и 4 стратегии поиска: `SearchByTitle`, `SearchByAuthor`, `SearchByYear`, `SearchByGenre` (**Strategy**). |
| `PublicationDecorator` | Базовый декоратор и конкретные декораторы `RareBookDecorator`, `NewArrivalDecorator` (**Decorator**). |
| `main.cpp` | Консольный пользовательский интерфейс и диспетчеризация пунктов меню. |

## 3. Применённые паттерны проектирования

1. **Singleton (Meyers Singleton)** в `Library::getInstance()` гарантирует единственную точку доступа к библиотечному фонду и потокобезопасную ленивую инициализацию (стандарт C++11+).
2. **Factory Method** в `PublicationFactory` устраняет дублирование создания объектов в `main.cpp` и `Library::loadFromFile()`.
3. **Strategy** в `SearchStrategy` позволяет динамически подменять и расширять алгоритмы поиска без изменения кода `Library` (принцип OCP).
4. **Decorator** в `PublicationDecorator` добавляет визуальные метки к изданиям во время выполнения, сохраняя прозрачность для стратегий поиска.

## 4. Сборка и настройка окружения

1. Установите компилятор C++17 (`g++` / MinGW-w64) и `CMake >= 3.16`.
2. Для запуска модульных тестов разместите исходники Google Test в `third_party/googletest`.
3. Выполните сборку:
   ```bash
   cmake -S . -B build
   cmake --build build
   ```

## 5. Порядок расширения функциональности

### Добавление нового типа издания (например, `Audiobook`)
1. Создайте класс `Audiobook : public Publication` в `include/Audiobook.h` и `src/Audiobook.cpp`, переопределив `display()`, `getType()` и `serialize()`.
2. Добавьте новое значение перечисления `Audiobook` в `PublicationFactory::Type` и обработку в `PublicationFactory::create()` / `createFromTypeName()`.
3. Добавьте модульные тесты в `tests/tests.cpp`.

### Добавление новой стратегии поиска (например, `SearchByIsbn`)
1. Создайте класс-наследник `SearchStrategy`, реализующий `matches(const Publication&, const std::string&)`.
2. Передайте объект новой стратегии в `Library::search(query, strategy)` или `Library::setSearchStrategy(...)` — изменение класса `Library` не требуется.

## 6. Система тестирования

Модульное и регрессионное тестирование реализовано на фреймворке **Google Test** (`tests/tests.cpp`):
- 26 автоматизированных тестов в 8 тестовых наборах (`BookTest`, `MagazineTest`, `ReaderTest`, `LibraryFixture`, `LibraryBoundaryTest`, `SingletonPatternTest`, `FactoryPatternTest`, `DecoratorPatternTest`).
- Общая тестовая фикстура `LibraryFixture` очищает состояние Singleton в `SetUp()` и `TearDown()`.
- Контроль покрытия кода выполняется флагом `--coverage` и утилитой `gcov` (достигнуто ~89,1 % покрытия строк).
