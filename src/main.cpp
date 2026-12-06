#include "Library.h"
#include "PublicationDecorator.h"
#include "PublicationFactory.h"
#include "Reader.h"
#include "SearchStrategy.h"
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
    std::cout << "\n===== Система учёта библиотеки (v2.0 — GoF Patterns) =====\n"
              << "1. Добавить издание (через PublicationFactory)\n"
              << "2. Добавить читателя\n"
              << "3. Выдать издание\n"
              << "4. Вернуть издание\n"
              << "5. Поиск издания (выбор SearchStrategy)\n"
              << "6. Вывести все издания и отчёт\n"
              << "7. Сохранить данные в файл\n"
              << "8. Загрузить данные из файла\n"
              << "0. Выход\n"
              << "Выберите пункт меню: ";
}

void handleAddPublication(Library& library) {
    std::string typeName;
    std::cout << "Тип издания (book / magazine): ";
    std::getline(std::cin, typeName);

    std::string title, isbn, extra1, extra2;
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

    if (typeName == "book" || typeName == "Book" || typeName == "книга") {
        std::cout << "Автор: ";
        std::getline(std::cin, extra1);
        std::cout << "Жанр: ";
        std::getline(std::cin, extra2);
    } else {
        std::cout << "Номер выпуска: ";
        std::getline(std::cin, extra1);
        std::cout << "Периодичность: ";
        std::getline(std::cin, extra2);
    }

    auto pub = PublicationFactory::createFromTypeName(typeName, title, year, isbn, extra1, extra2);

    std::cout << "Метка издания (0 — без метки, 1 — Редкое издание, 2 — Новинка): ";
    int badge = 0;
    if (std::cin >> badge) {
        clearInputLine();
        if (badge == 1) {
            pub = std::make_shared<RareBookDecorator>(pub);
        } else if (badge == 2) {
            pub = std::make_shared<NewArrivalDecorator>(pub);
        }
    } else {
        std::cin.clear();
        clearInputLine();
    }

    library.addPublication(std::move(pub));
    std::cout << "Издание успешно добавлено.\n";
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

void handleSearch(Library& library) {
    std::cout << "Стратегия поиска (1 — по названию, 2 — по автору, 3 — по году, 4 — по жанру): ";
    int strat = 1;
    if (!(std::cin >> strat)) {
        std::cin.clear();
        clearInputLine();
        throw std::invalid_argument("Ожидалось число от 1 до 4");
    }
    clearInputLine();

    switch (strat) {
        case 1:
            library.setSearchStrategy(std::make_unique<SearchByTitle>());
            break;
        case 2:
            library.setSearchStrategy(std::make_unique<SearchByAuthor>());
            break;
        case 3:
            library.setSearchStrategy(std::make_unique<SearchByYear>());
            break;
        case 4:
            library.setSearchStrategy(std::make_unique<SearchByGenre>());
            break;
        default:
            throw std::invalid_argument("Неизвестная стратегия поиска");
    }

    std::string query;
    std::cout << "Поисковый запрос: ";
    std::getline(std::cin, query);
    auto found = library.search(query);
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

    Library& library = Library::getInstance();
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
