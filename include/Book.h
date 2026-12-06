/**
 * @file Book.h
 * @brief Объявление класса Book (Книга).
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-06
 * @version 2.1.0
 */

#ifndef BOOK_H
#define BOOK_H

#include "Publication.h"
#include <string>

/**
 * @brief Класс, описывающий книгу в библиотечном каталоге.
 *
 * Наследник абстрактного класса Publication, добавляющий сведения об авторе и жанре.
 * @code
 * Book book("1984", 1949, "978-0451524935", "Orwell", "Dystopia");
 * book.display();
 * @endcode
 * @see Publication, PublicationFactory
 */
class Book : public Publication {
private:
    std::string author_; ///< Автор книги.
    std::string genre_;  ///< Жанр книги.

public:
    /**
     * @brief Конструктор книги.
     * @param title Название книги.
     * @param year Год выпуска.
     * @param isbn Код ISBN.
     * @param author ФИО автора (не может быть пустым).
     * @param genre Жанр произведения (не может быть пустым).
     * @throws std::invalid_argument При некорректных базовых полях, пустом авторе или жанре.
     */
    Book(const std::string& title,
         int year,
         const std::string& isbn,
         const std::string& author,
         const std::string& genre);

    /** @brief Возвращает автора книги. @return Константная ссылка на строку автора. */
    const std::string& getAuthor() const { return author_; }

    /** @brief Возвращает жанр книги. @return Константная ссылка на строку жанра. */
    const std::string& getGenre() const { return genre_; }

    /** @copydoc Publication::display */
    void display(std::ostream& os = std::cout) const override;

    /** @brief Возвращает тип "Book". @return Строка "Book". */
    std::string getType() const override { return "Book"; }

    /** @copydoc Publication::serialize */
    std::string serialize() const override;
};

#endif // BOOK_H
