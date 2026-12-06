#ifndef SEARCH_STRATEGY_H
#define SEARCH_STRATEGY_H

#include "Publication.h"
#include <string>

// Поведенческий паттерн Strategy — интерфейс стратегии поиска изданий
class SearchStrategy {
public:
    virtual ~SearchStrategy() = default;
    virtual bool matches(const Publication& pub, const std::string& query) const = 0;
    virtual std::string getName() const = 0;
};

class SearchByTitle : public SearchStrategy {
public:
    bool matches(const Publication& pub, const std::string& query) const override;
    std::string getName() const override { return "ByTitle"; }
};

class SearchByAuthor : public SearchStrategy {
public:
    bool matches(const Publication& pub, const std::string& query) const override;
    std::string getName() const override { return "ByAuthor"; }
};

class SearchByYear : public SearchStrategy {
public:
    bool matches(const Publication& pub, const std::string& query) const override;
    std::string getName() const override { return "ByYear"; }
};

class SearchByGenre : public SearchStrategy {
public:
    bool matches(const Publication& pub, const std::string& query) const override;
    std::string getName() const override { return "ByGenre"; }
};

#endif // SEARCH_STRATEGY_H
