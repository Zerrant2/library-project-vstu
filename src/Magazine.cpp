#include "Magazine.h"
#include <sstream>

Magazine::Magazine(const std::string& title,
                   int year,
                   const std::string& issn,
                   int issueNumber,
                   const std::string& periodicity)
    : Publication(title, year, issn), issueNumber_(issueNumber), periodicity_(periodicity) {
    if (issueNumber_ <= 0) {
        throw std::invalid_argument("Номер выпуска журнала должен быть положительным");
    }
    if (periodicity_.empty()) {
        throw std::invalid_argument("Периодичность журнала не может быть пустой");
    }
}

void Magazine::display(std::ostream& os) const {
    os << "[Журнал] \"" << title_ << "\" №" << issueNumber_
       << " (" << periodicity_ << ") | Год: " << year_
       << " | ISSN: " << isbn_
       << " | Статус: " << (issued_ ? ("выдан (" + issuedToCard_ + ")") : "в наличии")
       << "\n";
}

std::string Magazine::serialize() const {
    std::ostringstream oss;
    oss << "MAGAZINE|" << title_ << "|" << year_ << "|" << isbn_ << "|"
        << issueNumber_ << "|" << periodicity_ << "|" << (issued_ ? "1" : "0") << "|" << issuedToCard_;
    return oss.str();
}
