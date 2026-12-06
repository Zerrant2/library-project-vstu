#ifndef PUBLICATION_H
#define PUBLICATION_H

#include <iostream>
#include <stdexcept>
#include <string>

// Абстрактный базовый класс «Издание»
class Publication {
protected:
    std::string title_;
    int year_;
    std::string isbn_;
    bool issued_;
    std::string issuedToCard_;

public:
    Publication(const std::string& title, int year, const std::string& isbn);
    virtual ~Publication() = default;

    // Геттеры (инкапсуляция)
    const std::string& getTitle() const { return title_; }
    int getYear() const { return year_; }
    const std::string& getIsbn() const { return isbn_; }
    bool isIssued() const { return issued_; }
    const std::string& getIssuedToCard() const { return issuedToCard_; }

    // Управление статусом выдачи
    void markIssued(const std::string& cardNumber);
    void markReturned();

    // Чисто виртуальные методы (полиморфизм)
    virtual void display(std::ostream& os = std::cout) const = 0;
    virtual std::string getType() const = 0;
    virtual std::string serialize() const = 0;
};

#endif // PUBLICATION_H
