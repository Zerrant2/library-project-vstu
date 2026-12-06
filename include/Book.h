#ifndef BOOK_H
#define BOOK_H

#include "Publication.h"
#include <string>

// Класс «Книга» — наследник Publication
class Book : public Publication {
private:
    std::string author_;
    std::string genre_;

public:
    Book(const std::string& title,
         int year,
         const std::string& isbn,
         const std::string& author,
         const std::string& genre);

    const std::string& getAuthor() const { return author_; }
    const std::string& getGenre() const { return genre_; }

    void display(std::ostream& os = std::cout) const override;
    std::string getType() const override { return "Book"; }
    std::string serialize() const override;
};

#endif // BOOK_H
