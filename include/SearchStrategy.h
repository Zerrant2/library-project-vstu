/**
 * @file SearchStrategy.h
 * @brief Объявление поведенческого паттерна Strategy для поиска изданий.
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-06
 * @version 2.1.0
 */

#ifndef SEARCH_STRATEGY_H
#define SEARCH_STRATEGY_H

#include "Publication.h"
#include <string>

/**
 * @brief Абстрактный интерфейс стратегии поиска изданий (паттерн Strategy).
 *
 * Позволяет добавлять новые критерии фильтрации каталога без модификации класса Library.
 * @see Library::search, SearchByTitle, SearchByAuthor, SearchByYear, SearchByGenre
 */
class SearchStrategy {
public:
    /** @brief Виртуальный деструктор стратегии. */
    virtual ~SearchStrategy() = default;

    /**
     * @brief Проверяет соответствие издания поисковому запросу.
     * @param pub Ссылка на проверяемое издание.
     * @param query Текстовый поисковый запрос.
     * @return true, если издание удовлетворяет критерию стратегии.
     */
    virtual bool matches(const Publication& pub, const std::string& query) const = 0;

    /**
     * @brief Возвращает имя стратегии поиска.
     * @return Строковое имя стратегии.
     */
    virtual std::string getName() const = 0;
};

/** @brief Стратегия поиска изданий по подстроке названия (регистронезависимо для ASCII). */
class SearchByTitle : public SearchStrategy {
public:
    /** @copydoc SearchStrategy::matches */
    bool matches(const Publication& pub, const std::string& query) const override;
    /** @brief Возвращает "ByTitle". */
    std::string getName() const override { return "ByTitle"; }
};

/** @brief Стратегия поиска книг по подстроке фамилии/имени автора. */
class SearchByAuthor : public SearchStrategy {
public:
    /** @copydoc SearchStrategy::matches */
    bool matches(const Publication& pub, const std::string& query) const override;
    /** @brief Возвращает "ByAuthor". */
    std::string getName() const override { return "ByAuthor"; }
};

/** @brief Стратегия поиска изданий по точному совпадению года выпуска. */
class SearchByYear : public SearchStrategy {
public:
    /** @copydoc SearchStrategy::matches */
    bool matches(const Publication& pub, const std::string& query) const override;
    /** @brief Возвращает "ByYear". */
    std::string getName() const override { return "ByYear"; }
};

/** @brief Стратегия поиска книг по подстроке жанра. */
class SearchByGenre : public SearchStrategy {
public:
    /** @copydoc SearchStrategy::matches */
    bool matches(const Publication& pub, const std::string& query) const override;
    /** @brief Возвращает "ByGenre". */
    std::string getName() const override { return "ByGenre"; }
};

#endif // SEARCH_STRATEGY_H
