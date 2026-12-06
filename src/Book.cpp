#include "Book.h"
#include <sstream>

Book::Book(const std::string& title,
           int year,
           const std::string& isbn,
           const std::string& author,
           const std::string& genre)
    : Publication(title, year, isbn), author_(author), genre_(genre) {
    if (author_.empty()) {
        throw std::invalid_argument("Автор книги не может быть пустым");
    }
    if (genre_.empty()) {
        throw std::invalid_argument("Жанр книги не может быть пустым");
    }
}

void Book::display(std::ostream& os) const {
    os << "[Книга] \"" << title_ << "\" | Автор: " << author_
       << " | Жанр: " << genre_ << " | Год: " << year_
       << " | ISBN: " << isbn_
       << " | Статус: " << (issued_ ? ("выдана (" + issuedToCard_ + ")") : "в наличии")
       << "\n";
}

std::string Book::serialize() const {
    std::ostringstream oss;
    oss << "BOOK|" << title_ << "|" << year_ << "|" << isbn_ << "|"
        << author_ << "|" << genre_ << "|" << (issued_ ? "1" : "0") << "|" << issuedToCard_;
    return oss.str();
}
