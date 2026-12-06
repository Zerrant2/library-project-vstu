#include "PublicationFactory.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>

std::shared_ptr<Publication> PublicationFactory::create(
    Type type,
    const std::string& title,
    int year,
    const std::string& isbn,
    const std::string& extra1,
    const std::string& extra2) {
    switch (type) {
        case Type::Book:
            return std::make_shared<Book>(title, year, isbn, extra1, extra2);
        case Type::Magazine: {
            int issueNumber = 0;
            try {
                issueNumber = std::stoi(extra1);
            } catch (const std::exception&) {
                throw std::invalid_argument("Номер выпуска журнала должен быть целым числом: " + extra1);
            }
            return std::make_shared<Magazine>(title, year, isbn, issueNumber, extra2);
        }
        default:
            throw std::invalid_argument("Неизвестный тип издания");
    }
}

std::shared_ptr<Publication> PublicationFactory::createFromTypeName(
    const std::string& typeName,
    const std::string& title,
    int year,
    const std::string& isbn,
    const std::string& extra1,
    const std::string& extra2) {
    std::string lower = typeName;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    if (lower == "book" || lower == "книга") {
        return create(Type::Book, title, year, isbn, extra1, extra2);
    }
    if (lower == "magazine" || lower == "журнал") {
        return create(Type::Magazine, title, year, isbn, extra1, extra2);
    }
    throw std::invalid_argument("Неподдерживаемый строковый тип издания: " + typeName);
}
