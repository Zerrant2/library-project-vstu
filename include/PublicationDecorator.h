/**
 * @file PublicationDecorator.h
 * @brief Объявление структурного паттерна Decorator для расширения вывода изданий.
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-06
 * @version 2.1.0
 */

#ifndef PUBLICATION_DECORATOR_H
#define PUBLICATION_DECORATOR_H

#include "Publication.h"
#include <memory>
#include <string>

/**
 * @brief Базовый декоратор издания (структурный паттерн Decorator).
 *
 * Позволяет динамически добавлять дополнительные метки и поведение к объекту Publication
 * без создания комбинаторного числа подклассов.
 * @see RareBookDecorator, NewArrivalDecorator
 */
class PublicationDecorator : public Publication {
protected:
    std::shared_ptr<Publication> wrapped_; ///< Оборачиваемый объект издания.

public:
    /**
     * @brief Конструктор декоратора.
     * @param wrapped Указатель на оборачиваемое издание (не может быть nullptr).
     * @throws std::invalid_argument Если передан пустой указатель.
     */
    explicit PublicationDecorator(std::shared_ptr<Publication> wrapped);

    /**
     * @brief Возвращает ссылку на оборачиваемый объект Publication.
     * @return Умный указатель на внутреннее издание.
     */
    const std::shared_ptr<Publication>& getWrapped() const { return wrapped_; }

    /** @copydoc Publication::isIssued */
    bool isIssued() const override { return wrapped_->isIssued(); }

    /** @copydoc Publication::getIssuedToCard */
    const std::string& getIssuedToCard() const override { return wrapped_->getIssuedToCard(); }

    /** @copydoc Publication::markIssued */
    void markIssued(const std::string& cardNumber) override { wrapped_->markIssued(cardNumber); }

    /** @copydoc Publication::markReturned */
    void markReturned() override { wrapped_->markReturned(); }

    /** @copydoc Publication::display */
    void display(std::ostream& os = std::cout) const override;

    /** @copydoc Publication::getType */
    std::string getType() const override { return wrapped_->getType(); }

    /** @copydoc Publication::serialize */
    std::string serialize() const override { return wrapped_->serialize(); }
};

/**
 * @brief Конкретный декоратор, добавляющий метку "[РЕДКОЕ ИЗДАНИЕ]" при выводе.
 */
class RareBookDecorator : public PublicationDecorator {
public:
    /** @brief Конструктор декоратора редкого издания. @param wrapped Оборачиваемое издание. */
    explicit RareBookDecorator(std::shared_ptr<Publication> wrapped);

    /** @brief Выводит префикс "[РЕДКОЕ ИЗДАНИЕ] " и делегирует вывод обёрнутому объекту. */
    void display(std::ostream& os = std::cout) const override;
};

/**
 * @brief Конкретный декоратор, добавляющий метку "[НОВИНКА]" при выводе.
 */
class NewArrivalDecorator : public PublicationDecorator {
public:
    /** @brief Конструктор декоратора нового поступления. @param wrapped Оборачиваемое издание. */
    explicit NewArrivalDecorator(std::shared_ptr<Publication> wrapped);

    /** @brief Выводит префикс "[НОВИНКА] " и делегирует вывод обёрнутому объекту. */
    void display(std::ostream& os = std::cout) const override;
};

#endif // PUBLICATION_DECORATOR_H
