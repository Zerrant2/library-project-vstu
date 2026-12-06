#ifndef READER_H
#define READER_H

#include <iostream>
#include <string>
#include <vector>

// Класс «Читатель»
class Reader {
private:
    std::string fullName_;
    std::string cardNumber_;
    std::vector<std::string> issuedIsbns_;

public:
    Reader(const std::string& fullName, const std::string& cardNumber);

    const std::string& getFullName() const { return fullName_; }
    const std::string& getCardNumber() const { return cardNumber_; }
    const std::vector<std::string>& getIssuedIsbns() const { return issuedIsbns_; }

    void addIssuedPublication(const std::string& isbn);
    void removeIssuedPublication(const std::string& isbn);
    bool hasPublication(const std::string& isbn) const;

    void display(std::ostream& os = std::cout) const;
    std::string serialize() const;
};

#endif // READER_H
