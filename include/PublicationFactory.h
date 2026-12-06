/**
 * @file PublicationFactory.h
 * @brief Объявление порождающего паттерна Factory Method (PublicationFactory).
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-06
 * @version 2.1.0
 */

#ifndef PUBLICATION_FACTORY_H
#define PUBLICATION_FACTORY_H

#include "Book.h"
#include "Magazine.h"
#include "Publication.h"
#include <memory>
#include <string>

/**
 * @brief Фабрика для централизованного создания объектов-изданий (паттерн Factory Method).
 *
 * Изолирует клиентский код и подсистему десериализации от конкретных классов Book и Magazine,
 * обеспечивая соблюдение принципа открытости/закрытости (OCP).
 * @code
 * auto book = PublicationFactory::create(
 *     PublicationFactory::Type::Book, "1984", 1949, "978-0451524935", "Orwell", "Dystopia");
 * @endcode
 * @see Publication, Book, Magazine
 */
class PublicationFactory {
public:
    /** @brief Поддерживаемые фабрикой типы изданий. */
    enum class Type {
        Book,     ///< Книга.
        Magazine  ///< Журнал.
    };

    /**
     * @brief Создаёт экземпляр издания по значению перечисления Type.
     * @param type Тип создаваемого издания.
     * @param title Название издания.
     * @param year Год выпуска.
     * @param isbn Код ISBN/ISSN.
     * @param extra1 Для книги — автор; для журнала — номер выпуска в виде строки.
     * @param extra2 Для книги — жанр; для журнала — периодичность.
     * @return Умный указатель std::shared_ptr<Publication> на созданный объект.
     * @throws std::invalid_argument При некорректных параметрах или неизвестном типе.
     */
    static std::shared_ptr<Publication> create(
        Type type,
        const std::string& title,
        int year,
        const std::string& isbn,
        const std::string& extra1,
        const std::string& extra2);

    /**
     * @brief Создаёт издание по строковому имени типа ("book", "magazine", "книга", "журнал").
     * @param typeName Строковое обозначение типа (регистронезависимо для ASCII).
     * @param title Название издания.
     * @param year Год выпуска.
     * @param isbn Код ISBN/ISSN.
     * @param extra1 Дополнительный атрибут 1 (автор / номер выпуска).
     * @param extra2 Дополнительный атрибут 2 (жанр / периодичность).
     * @return Умный указатель на созданное издание.
     * @throws std::invalid_argument Если строковый тип не распознан.
     */
    static std::shared_ptr<Publication> createFromTypeName(
        const std::string& typeName,
        const std::string& title,
        int year,
        const std::string& isbn,
        const std::string& extra1,
        const std::string& extra2);
};

#endif // PUBLICATION_FACTORY_H
