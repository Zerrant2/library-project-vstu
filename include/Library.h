/**
 * @file Library.h
 * @brief Объявление класса Library (Singleton-менеджер библиотечного фонда).
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-06
 * @version 2.1.0
 */

#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "Magazine.h"
#include "Publication.h"
#include "PublicationFactory.h"
#include "Reader.h"
#include "SearchStrategy.h"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

/**
 * @brief Центральный класс управления фондом изданий и читателями библиотеки.
 *
 * Реализован по порождающему паттерну Meyers Singleton (гарантированная потокобезопасная
 * ленивая инициализация в стандарте C++11 и выше). Использует композицию со стратегиями
 * поиска (SearchStrategy) и фабрику PublicationFactory при загрузке данных из файла.
 * @code
 * Library& lib = Library::getInstance();
 * lib.addPublication(PublicationFactory::create(
 *     PublicationFactory::Type::Book, "1984", 1949, "ISBN", "Orwell", "Dystopia"));
 * auto found = lib.search("Orwell", SearchByAuthor());
 * @endcode
 * @see PublicationFactory, SearchStrategy, Reader
 */
class Library {
private:
    std::vector<std::shared_ptr<Publication>> publications_; ///< Каталог изданий.
    std::vector<Reader> readers_;                            ///< Реестр читателей.
    std::unique_ptr<SearchStrategy> searchStrategy_;         ///< Активная стратегия поиска.
    static constexpr std::size_t kMaxPublications = 1000;    ///< Максимальная вместимость каталога.

    Library();
    ~Library() = default;

public:
    /**
     * @brief Возвращает единственный экземпляр класса Library (Meyers Singleton).
     * @return Ссылка на глобальный объект Library.
     */
    static Library& getInstance();

    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;
    Library(Library&&) = delete;
    Library& operator=(Library&&) = delete;

    /**
     * @brief Добавляет новое издание в каталог библиотеки.
     * @param pub Умный указатель на издание.
     * @throws std::invalid_argument Если pub == nullptr.
     * @throws std::overflow_error Если достигнут предел вместимости каталога (1000).
     * @throws std::runtime_error Если издание с таким ISBN/ISSN уже существует.
     */
    void addPublication(std::shared_ptr<Publication> pub);

    /**
     * @brief Регистрирует нового читателя.
     * @param reader Объект читателя.
     * @throws std::runtime_error Если читатель с таким номером билета уже существует.
     */
    void addReader(const Reader& reader);

    /**
     * @brief Оформляет выдачу издания зарегистрированному читателю.
     * @param isbn Код ISBN/ISSN издания.
     * @param cardNumber Номер читательского билета.
     * @throws std::runtime_error Если издание или читатель не найдены либо издание уже выдано.
     */
    void issuePublication(const std::string& isbn, const std::string& cardNumber);

    /**
     * @brief Оформляет возврат издания от читателя в библиотеку.
     * @param isbn Код ISBN/ISSN издания.
     * @param cardNumber Номер читательского билета.
     * @throws std::runtime_error Если издание не найдено, не выдавалось или выдано другому читателю.
     */
    void returnPublication(const std::string& isbn, const std::string& cardNumber);

    /**
     * @brief Устанавливает активную стратегию поиска по умолчанию.
     * @param strategy Уникальный указатель на объект стратегии.
     * @throws std::invalid_argument Если strategy == nullptr.
     */
    void setSearchStrategy(std::unique_ptr<SearchStrategy> strategy);

    /**
     * @brief Выполняет поиск изданий с использованием явно переданной стратегии.
     * @param query Поисковый запрос.
     * @param strategy Конкретная реализация SearchStrategy.
     * @return Вектор указателей на найденные издания.
     */
    std::vector<std::shared_ptr<Publication>> search(
        const std::string& query, const SearchStrategy& strategy) const;

    /**
     * @brief Выполняет поиск изданий с использованием текущей активной стратегии.
     * @param query Поисковый запрос.
     * @return Вектор указателей на найденные издания.
     */
    std::vector<std::shared_ptr<Publication>> search(const std::string& query) const;

    /**
     * @brief Ищет первое подходящее издание по ISBN или подстроке названия.
     * @param query ISBN или фрагмент названия.
     * @return Указатель на найденное издание или nullptr.
     */
    std::shared_ptr<Publication> findPublication(const std::string& query) const;

    /**
     * @brief Ищет издание по точному совпадению ISBN/ISSN.
     * @param isbn Код ISBN/ISSN.
     * @return Указатель на издание или nullptr.
     */
    std::shared_ptr<Publication> findByIsbn(const std::string& isbn) const;

    /**
     * @brief Ищет все издания по ISBN или подстроке названия.
     * @param query Строка поиска.
     * @return Вектор найденных изданий.
     */
    std::vector<std::shared_ptr<Publication>> searchPublications(const std::string& query) const;

    /**
     * @brief Ищет читателя по номеру читательского билета.
     * @param cardNumber Номер читательского билета.
     * @return Указатель на константный объект Reader или nullptr.
     */
    const Reader* findReader(const std::string& cardNumber) const;

    /** @brief Выводит все издания каталога в поток. @param os Выходной поток. */
    void displayAllPublications(std::ostream& os = std::cout) const;

    /** @brief Выводит всех зарегистрированных читателей в поток. @param os Выходной поток. */
    void displayAllReaders(std::ostream& os = std::cout) const;

    /** @brief Выводит сводный отчёт по фонду и читателям. @param os Выходной поток. */
    void displayReport(std::ostream& os = std::cout) const;

    /** @brief Возвращает общее количество изданий в каталоге. @return Количество изданий. */
    std::size_t getPublicationCount() const { return publications_.size(); }

    /** @brief Возвращает количество зарегистрированных читателей. @return Количество читателей. */
    std::size_t getReaderCount() const { return readers_.size(); }

    /** @brief Возвращает неизменяемый список всех изданий. @return Ссылка на вектор изданий. */
    const std::vector<std::shared_ptr<Publication>>& getPublications() const { return publications_; }

    /** @brief Возвращает неизменяемый список всех читателей. @return Ссылка на вектор читателей. */
    const std::vector<Reader>& getReaders() const { return readers_; }

    /**
     * @brief Сохраняет каталог изданий и реестр читателей в текстовый файл.
     * @param filename Путь к выходному файлу.
     * @throws std::runtime_error Если файл не может быть открыт для записи.
     */
    void saveToFile(const std::string& filename) const;

    /**
     * @brief Загружает состояние библиотеки из файла с использованием PublicationFactory.
     * @param filename Путь к входному файлу.
     * @throws std::runtime_error Если файл не может быть открыт для чтения.
     */
    void loadFromFile(const std::string& filename);

    /**
     * @brief Очищает каталог, список читателей и сбрасывает стратегию поиска на SearchByTitle.
     */
    void clear();
};

#endif // LIBRARY_H
