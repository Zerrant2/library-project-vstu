#include "Reader.h"
#include <algorithm>
#include <sstream>
#include <stdexcept>

Reader::Reader(const std::string& fullName, const std::string& cardNumber)
    : fullName_(fullName), cardNumber_(cardNumber) {
    if (fullName_.empty()) {
        throw std::invalid_argument("ФИО читателя не может быть пустым");
    }
    if (cardNumber_.empty()) {
        throw std::invalid_argument("Номер читательского билета не может быть пустым");
    }
}

void Reader::addIssuedPublication(const std::string& isbn) {
    if (hasPublication(isbn)) {
        throw std::runtime_error("Издание уже числится за читателем");
    }
    issuedIsbns_.push_back(isbn);
}

void Reader::removeIssuedPublication(const std::string& isbn) {
    auto it = std::find(issuedIsbns_.begin(), issuedIsbns_.end(), isbn);
    if (it == issuedIsbns_.end()) {
        throw std::runtime_error("Данное издание не выдавалось этому читателю");
    }
    issuedIsbns_.erase(it);
}

bool Reader::hasPublication(const std::string& isbn) const {
    return std::find(issuedIsbns_.begin(), issuedIsbns_.end(), isbn) != issuedIsbns_.end();
}

void Reader::display(std::ostream& os) const {
    os << "[Читатель] " << fullName_ << " | Билет: " << cardNumber_
       << " | На руках изданий: " << issuedIsbns_.size() << "\n";
}

std::string Reader::serialize() const {
    std::ostringstream oss;
    oss << "READER|" << fullName_ << "|" << cardNumber_;
    for (const auto& isbn : issuedIsbns_) {
        oss << "|" << isbn;
    }
    return oss.str();
}
