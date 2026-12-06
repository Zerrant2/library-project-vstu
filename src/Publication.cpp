#include "Publication.h"

Publication::Publication(const std::string& title, int year, const std::string& isbn)
    : title_(title), year_(year), isbn_(isbn), issued_(false), issuedToCard_("") {
    if (title_.empty()) {
        throw std::invalid_argument("Название издания не может быть пустым");
    }
    if (year_ <= 0 || year_ > 2100) {
        throw std::invalid_argument("Некорректный год выпуска издания");
    }
    if (isbn_.empty()) {
        throw std::invalid_argument("ISBN/ISSN издания не может быть пустым");
    }
}

void Publication::markIssued(const std::string& cardNumber) {
    if (issued_) {
        throw std::runtime_error("Издание уже выдано читателю: " + issuedToCard_);
    }
    if (cardNumber.empty()) {
        throw std::invalid_argument("Номер читательского билета не может быть пустым");
    }
    issued_ = true;
    issuedToCard_ = cardNumber;
}

void Publication::markReturned() {
    if (!issued_) {
        throw std::runtime_error("Издание не числится выданным");
    }
    issued_ = false;
    issuedToCard_.clear();
}
