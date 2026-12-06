#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "Magazine.h"
#include "Publication.h"
#include "Reader.h"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// Класс «Библиотека» — управление каталогом изданий и читателями
class Library {
private:
    std::vector<std::shared_ptr<Publication>> publications_;
    std::vector<Reader> readers_;
    static constexpr std::size_t kMaxPublications = 1000;

public:
    Library() = default;

    // Управление каталогом и читателями
    void addPublication(std::shared_ptr<Publication> pub);
    void addReader(const Reader& reader);

    // Выдача и возврат
    void issuePublication(const std::string& isbn, const std::string& cardNumber);
    void returnPublication(const std::string& isbn, const std::string& cardNumber);

    // Поиск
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

    // Сохранение и загрузка (опциональное требование)
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    void clear();
};

#endif // LIBRARY_H
