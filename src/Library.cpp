#include "Library.h"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {

std::vector<std::string> splitLine(const std::string& line, char delim) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, delim)) {
        parts.push_back(item);
    }
    return parts;
}

} // namespace

Library::Library()
    : searchStrategy_(std::make_unique<SearchByTitle>()) {}

Library& Library::getInstance() {
    static Library instance;
    return instance;
}

void Library::addPublication(std::shared_ptr<Publication> pub) {
    if (!pub) {
        throw std::invalid_argument("Нельзя добавить пустой указатель на издание");
    }
    if (publications_.size() >= kMaxPublications) {
        throw std::overflow_error("Достигнут максимальный размер каталога библиотеки");
    }
    if (findByIsbn(pub->getIsbn()) != nullptr) {
        throw std::runtime_error("Издание с таким ISBN/ISSN уже существует: " + pub->getIsbn());
    }
    publications_.push_back(std::move(pub));
}

void Library::addReader(const Reader& reader) {
    if (findReader(reader.getCardNumber()) != nullptr) {
        throw std::runtime_error("Читатель с таким номером билета уже зарегистрирован: " + reader.getCardNumber());
    }
    readers_.push_back(reader);
}

void Library::issuePublication(const std::string& isbn, const std::string& cardNumber) {
    auto pub = findByIsbn(isbn);
    if (!pub) {
        throw std::runtime_error("Издание с ISBN/ISSN \"" + isbn + "\" не найдено");
    }
    auto readerIt = std::find_if(readers_.begin(), readers_.end(),
                                 [&](const Reader& r) { return r.getCardNumber() == cardNumber; });
    if (readerIt == readers_.end()) {
        throw std::runtime_error("Читатель с билетом \"" + cardNumber + "\" не найден");
    }
    if (pub->isIssued()) {
        throw std::runtime_error("Издание \"" + pub->getTitle() + "\" уже выдано");
    }
    pub->markIssued(cardNumber);
    readerIt->addIssuedPublication(isbn);
}

void Library::returnPublication(const std::string& isbn, const std::string& cardNumber) {
    auto pub = findByIsbn(isbn);
    if (!pub) {
        throw std::runtime_error("Издание с ISBN/ISSN \"" + isbn + "\" не найдено");
    }
    if (!pub->isIssued()) {
        throw std::runtime_error("Издание \"" + pub->getTitle() + "\" не было выдано");
    }
    if (pub->getIssuedToCard() != cardNumber) {
        throw std::runtime_error("Издание выдано другому читателю (" + pub->getIssuedToCard() + ")");
    }
    auto readerIt = std::find_if(readers_.begin(), readers_.end(),
                                 [&](const Reader& r) { return r.getCardNumber() == cardNumber; });
    if (readerIt == readers_.end()) {
        throw std::runtime_error("Читатель с билетом \"" + cardNumber + "\" не найден");
    }
    pub->markReturned();
    readerIt->removeIssuedPublication(isbn);
}

void Library::setSearchStrategy(std::unique_ptr<SearchStrategy> strategy) {
    if (!strategy) {
        throw std::invalid_argument("Стратегия поиска не может быть пустой");
    }
    searchStrategy_ = std::move(strategy);
}

std::vector<std::shared_ptr<Publication>> Library::search(
    const std::string& query, const SearchStrategy& strategy) const {
    std::vector<std::shared_ptr<Publication>> result;
    for (const auto& pub : publications_) {
        if (strategy.matches(*pub, query)) {
            result.push_back(pub);
        }
    }
    return result;
}

std::vector<std::shared_ptr<Publication>> Library::search(const std::string& query) const {
    return search(query, *searchStrategy_);
}

std::shared_ptr<Publication> Library::findByIsbn(const std::string& isbn) const {
    for (const auto& pub : publications_) {
        if (pub->getIsbn() == isbn) {
            return pub;
        }
    }
    return nullptr;
}

std::shared_ptr<Publication> Library::findPublication(const std::string& query) const {
    if (query.empty()) {
        return nullptr;
    }
    if (auto byIsbn = findByIsbn(query)) {
        return byIsbn;
    }
    auto found = search(query, SearchByTitle());
    return found.empty() ? nullptr : found.front();
}

std::vector<std::shared_ptr<Publication>> Library::searchPublications(const std::string& query) const {
    if (query.empty()) {
        return {};
    }
    if (auto byIsbn = findByIsbn(query)) {
        return {byIsbn};
    }
    return search(query, SearchByTitle());
}

const Reader* Library::findReader(const std::string& cardNumber) const {
    for (const auto& r : readers_) {
        if (r.getCardNumber() == cardNumber) {
            return &r;
        }
    }
    return nullptr;
}

void Library::displayAllPublications(std::ostream& os) const {
    if (publications_.empty()) {
        os << "Каталог изданий пуст.\n";
        return;
    }
    for (const auto& pub : publications_) {
        pub->display(os);
    }
}

void Library::displayAllReaders(std::ostream& os) const {
    if (readers_.empty()) {
        os << "Список читателей пуст.\n";
        return;
    }
    for (const auto& r : readers_) {
        r.display(os);
    }
}

void Library::displayReport(std::ostream& os) const {
    std::size_t books = 0;
    std::size_t magazines = 0;
    std::size_t issued = 0;
    for (const auto& pub : publications_) {
        if (pub->getType() == "Book") {
            ++books;
        } else if (pub->getType() == "Magazine") {
            ++magazines;
        }
        if (pub->isIssued()) {
            ++issued;
        }
    }
    os << "=== Отчёт библиотеки ===\n"
       << "Всего изданий: " << publications_.size()
       << " (книг: " << books << ", журналов: " << magazines << ")\n"
       << "Выдано: " << issued << " | В наличии: " << (publications_.size() - issued) << "\n"
       << "Зарегистрировано читателей: " << readers_.size() << "\n";
}

void Library::saveToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) {
        throw std::runtime_error("Не удалось открыть файл для записи: " + filename);
    }
    for (const auto& pub : publications_) {
        out << pub->serialize() << "\n";
    }
    for (const auto& r : readers_) {
        out << r.serialize() << "\n";
    }
}

void Library::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        throw std::runtime_error("Не удалось открыть файл для чтения: " + filename);
    }
    clear();
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        auto parts = splitLine(line, '|');
        if (parts.empty()) {
            continue;
        }
        if ((parts[0] == "BOOK" || parts[0] == "MAGAZINE") && parts.size() >= 7) {
            auto pub = PublicationFactory::createFromTypeName(
                parts[0], parts[1], std::stoi(parts[2]), parts[3], parts[4], parts[5]);
            if (parts[6] == "1" && parts.size() >= 8 && !parts[7].empty()) {
                pub->markIssued(parts[7]);
            }
            publications_.push_back(std::move(pub));
        } else if (parts[0] == "READER" && parts.size() >= 3) {
            Reader reader(parts[1], parts[2]);
            for (std::size_t i = 3; i < parts.size(); ++i) {
                if (!parts[i].empty()) {
                    reader.addIssuedPublication(parts[i]);
                }
            }
            readers_.push_back(reader);
        }
    }
}

void Library::clear() {
    publications_.clear();
    readers_.clear();
    searchStrategy_ = std::make_unique<SearchByTitle>();
}
