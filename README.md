# Library Management System — Система учёта библиотечного фонда

Консольное объектно-ориентированное приложение на **C++17** для автоматизации учёта библиотечного фонда, разработанное в рамках цикла лабораторных работ №1–4 по дисциплине «Программная инженерия» (ВолгГТУ, каф. САПРиПК).

## Возможности

- учёт книг (`Book`) и периодических изданий (`Magazine`) с полиморфным хранением через `std::shared_ptr<Publication>`;
- регистрация читателей (`Reader`) и контроль выданных изданий;
- выдача и возврат изданий с обработкой исключительных ситуаций;
- расширяемый поиск изданий по названию, автору, году выпуска и жанру (паттерн **Strategy**);
- централизованное создание изданий по типу (паттерн **Factory Method**);
- потокобезопасное единое хранилище фонда (паттерн **Meyers Singleton**);
- динамическая маркировка изданий метками «Редкое издание» и «Новинка» (паттерн **Decorator**);
- сохранение и загрузка каталога и читателей в текстовый файл;
- модульное тестирование с помощью **Google Test** (26 тестов, покрытие кода ~89 % по `gcov`).

## Стек технологий и требования к окружению

- Язык: **C++17** (STL, умные указатели)
- Компилятор: **GCC (MinGW-w64 / UCRT64)**, Clang или MSVC с поддержкой C++17
- Система сборки: **CMake 3.16+**
- Тестирование: **Google Test v1.15.2**, анализ покрытия **gcov**
- Документирование: **Doxygen + Graphviz**, Markdown, UML 2.5

## Сборка и запуск

### Сборка через CMake

```bash
mkdir build && cd build
cmake ..
cmake --build .
./library
```

### Прямая сборка компилятором `g++`

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude \
    src/Publication.cpp src/Book.cpp src/Magazine.cpp src/Reader.cpp \
    src/PublicationFactory.cpp src/PublicationDecorator.cpp src/SearchStrategy.cpp \
    src/Library.cpp src/main.cpp -o build/library
./build/library
```

### Запуск модульных тестов (Google Test)

```bash
ctest --output-on-failure
```

### Генерация API-документации (Doxygen)

```bash
doxygen Doxyfile
```

После генерации откройте `docs/api/html/index.html` в браузере.

## Структура проекта

```text
library-project/
├── README.md
├── Doxyfile
├── CMakeLists.txt
├── .gitignore
├── docs/
│   ├── user_guide.md           # Руководство пользователя
│   ├── programmer_guide.md     # Руководство программиста
│   ├── program_description.md  # Описание программы (ГОСТ 19.402-78)
│   ├── diagrams/
│   │   ├── class_diagram_lab1.png
│   │   ├── class_diagram.png
│   │   ├── sequence_diagram.png
│   │   └── usecase_diagram.png
│   └── api/html/index.html     # Справочник API (HTML)
├── include/                    # Заголовочные файлы (.h) с Doxygen-комментариями
├── src/                        # Исходные файлы реализации (.cpp)
└── tests/                      # Модульные тесты (Google Test)
```

## Автор и лицензия

- **Автор:** Калюжный А.О., группа САПР-2.4 (ВолгГТУ)
- **Преподаватель:** Борзин Р.Ю.
- **Лицензия:** MIT (учебный проект)
