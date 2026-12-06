#ifndef PUBLICATION_FACTORY_H
#define PUBLICATION_FACTORY_H

#include "Book.h"
#include "Magazine.h"
#include "Publication.h"
#include <memory>
#include <string>

// Порождающий паттерн Factory Method — централизованное создание изданий
class PublicationFactory {
public:
    enum class Type { Book, Magazine };

    static std::shared_ptr<Publication> create(
        Type type,
        const std::string& title,
        int year,
        const std::string& isbn,
        const std::string& extra1,
        const std::string& extra2);

    static std::shared_ptr<Publication> createFromTypeName(
        const std::string& typeName,
        const std::string& title,
        int year,
        const std::string& isbn,
        const std::string& extra1,
        const std::string& extra2);
};

#endif // PUBLICATION_FACTORY_H
