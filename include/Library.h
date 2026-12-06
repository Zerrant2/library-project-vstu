#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "Magazine.h"
#include "Publication.h"
#include "PublicationFactory.h"
#include "Reader.h"
#include "SearchStrategy.h"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// Класс «Библиотека» — реализован по паттерну Meyers Singleton (потокобезопасен в C++11+)
class Library {
private:
    std::vector<std::shared_ptr<Publication>> publications_;
    std::vector<Reader> readers_;
    std::unique_ptr<SearchStrategy> searchStrategy_;
    static constexpr std::size_t kMaxPublications = 1000;

    Library();
    ~Library() = default;

public:
    static Library& getInstance();

    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;
    Library(Library&&) = delete;
    Library& operator=(Library&&) = delete;

    // Управление каталогом и читателями
    void addPublication(std::shared_ptr<Publication> pub);
    void addReader(const Reader& reader);

    // Выдача и возврат
    void issuePublication(const std::string& isbn, const std::string& cardNumber);
    void returnPublication(const std::string& isbn, const std::string& cardNumber);

    // Поиск с применением паттерна Strategy
    void setSearchStrategy(std::unique_ptr<SearchStrategy> strategy);
    std::vector<std::shared_ptr<Publication>> search(
        const std::string& query, const SearchStrategy& strategy) const;
    std::vector<std::shared_ptr<Publication>> search(const std::string& query) const;

    // Совместимость с API ЛР №1–2
    std::shared_ptr<Publication> findPublication(const std::string& query) const;
    std::shared_ptr<Publication> findByIsbn(const std::string& isbn) const;
    std::vector<std::shared_ptr<Publication>> searchPublications(const std::string& query) const;
    const Reader* findReader(const std::string& cardNumber) const;

    // Вывод и статистика
    void displayAllPublications(std::ostream& os = std::cout) const;
    void displayAllReaders(std::ostream& os = std::cout) const;
    void displayReport(std::ostream& os = std::cout) const;

    std::size_t getPublicationCount() const { return publications_.size(); }
    std::size_t getReaderCount() const { return readers_.size(); }
    const std::vector<std::shared_ptr<Publication>>& getPublications() const { return publications_; }
    const std::vector<Reader>& getReaders() const { return readers_; }

    // Сохранение и загрузка (использует PublicationFactory)
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    void clear();
};

#endif // LIBRARY_H
