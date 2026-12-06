#include "Book.h"
#include "Library.h"
#include "Magazine.h"
#include "Reader.h"
#include <iostream>
#include <limits>
#include <memory>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

void clearInputLine() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void printMenu() {
    std::cout << "\n===== Система учёта библиотеки =====\n"
              << "1. Добавить издание (книга / журнал)\n"
              << "2. Добавить читателя\n"
              << "3. Выдать издание\n"
              << "4. Вернуть издание\n"
              << "5. Поиск издания\n"
              << "6. Вывести все издания и отчёт\n"
              << "7. Сохранить данные в файл\n"
              << "8. Загрузить данные из файла\n"
              << "0. Выход\n"
              << "Выберите пункт меню: ";
}

void handleAddPublication(Library& library) {
    int typeChoice = 0;
    std::cout << "Тип издания (1 — Книга, 2 — Журнал): ";
    if (!(std::cin >> typeChoice)) {
        std::cin.clear();
        clearInputLine();
        throw std::invalid_argument("Ожидалось число 1 или 2");
    }
    clearInputLine();

    std::string title, isbn;
    int year = 0;
    std::cout << "Название: ";
    std::getline(std::cin, title);
    std::cout << "Год выпуска: ";
    if (!(std::cin >> year)) {
        std::cin.clear();
        clearInputLine();
        throw std::invalid_argument("Год выпуска должен быть целым числом");
    }
    clearInputLine();
    std::cout << "ISBN/ISSN: ";
    std::getline(std::cin, isbn);

    if (typeChoice == 1) {
        std::string author, genre;
        std::cout << "Автор: ";
        std::getline(std::cin, author);
        std::cout << "Жанр: ";
        std::getline(std::cin, genre);
        library.addPublication(std::make_shared<Book>(title, year, isbn, author, genre));
        std::cout << "Книга успешно добавлена.\n";
    } else if (typeChoice == 2) {
        int issueNum = 0;
        std::string periodicity;
        std::cout << "Номер выпуска: ";
        if (!(std::cin >> issueNum)) {
            std::cin.clear();
            clearInputLine();
            throw std::invalid_argument("Номер выпуска должен быть целым числом");
        }
        clearInputLine();
        std::cout << "Периодичность: ";
        std::getline(std::cin, periodicity);
        library.addPublication(std::make_shared<Magazine>(title, year, isbn, issueNum, periodicity));
        std::cout << "Журнал успешно добавлен.\n";
    } else {
        throw std::invalid_argument("Неизвестный тип издания");
    }
}

void handleAddReader(Library& library) {
    std::string name, card;
    std::cout << "ФИО читателя: ";
    std::getline(std::cin, name);
    std::cout << "Номер читательского билета: ";
    std::getline(std::cin, card);
    library.addReader(Reader(name, card));
    std::cout << "Читатель успешно зарегистрирован.\n";
}

void handleIssue(Library& library) {
    std::string isbn, card;
    std::cout << "ISBN/ISSN издания: ";
    std::getline(std::cin, isbn);
    std::cout << "Номер читательского билета: ";
    std::getline(std::cin, card);
    library.issuePublication(isbn, card);
    std::cout << "Издание выдано читателю.\n";
}

void handleReturn(Library& library) {
    std::string isbn, card;
    std::cout << "ISBN/ISSN издания: ";
    std::getline(std::cin, isbn);
    std::cout << "Номер читательского билета: ";
    std::getline(std::cin, card);
    library.returnPublication(isbn, card);
    std::cout << "Издание возвращено в библиотеку.\n";
}

void handleSearch(const Library& library) {
    std::string query;
    std::cout << "Введите название (или его часть) либо ISBN/ISSN: ";
    std::getline(std::cin, query);
    auto found = library.searchPublications(query);
    if (found.empty()) {
        std::cout << "Издания по запросу \"" << query << "\" не найдены.\n";
        return;
    }
    std::cout << "Найдено изданий: " << found.size() << "\n";
    for (const auto& pub : found) {
        pub->display(std::cout);
    }
}

} // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Library library;
    int choice = -1;

    while (true) {
        printMenu();
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            clearInputLine();
            std::cout << "Ошибка ввода. Введите номер пункта меню.\n";
            continue;
        }
        clearInputLine();

        if (choice == 0) {
            std::cout << "Завершение работы программы.\n";
            break;
        }

        try {
            switch (choice) {
                case 1:
                    handleAddPublication(library);
                    break;
                case 2:
                    handleAddReader(library);
                    break;
                case 3:
                    handleIssue(library);
                    break;
                case 4:
                    handleReturn(library);
                    break;
                case 5:
                    handleSearch(library);
                    break;
                case 6:
                    library.displayAllPublications(std::cout);
                    library.displayAllReaders(std::cout);
                    library.displayReport(std::cout);
                    break;
                case 7: {
                    std::string fname;
                    std::cout << "Имя файла для сохранения: ";
                    std::getline(std::cin, fname);
                    library.saveToFile(fname);
                    std::cout << "Данные сохранены в файл " << fname << "\n";
                    break;
                }
                case 8: {
                    std::string fname;
                    std::cout << "Имя файла для загрузки: ";
                    std::getline(std::cin, fname);
                    library.loadFromFile(fname);
                    std::cout << "Данные загружены из файла " << fname << "\n";
                    break;
                }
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
