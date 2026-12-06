/**
 * @file Publication.h
 * @brief Объявление абстрактного базового класса Publication.
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-06
 * @version 2.1.0
 */

#ifndef PUBLICATION_H
#define PUBLICATION_H

#include <iostream>
#include <stdexcept>
#include <string>

/**
 * @brief Абстрактный базовый класс, представляющий печатное издание в библиотеке.
 *
 * Инкапсулирует общие атрибуты (название, год выпуска, ISBN/ISSN, статус выдачи)
 * и задаёт полиморфный интерфейс отображения и сериализации для конкретных типов изданий.
 * @see Book, Magazine, PublicationDecorator
 */
class Publication {
protected:
    std::string title_;         ///< Название издания.
    int year_;                  ///< Год выпуска издания.
    std::string isbn_;          ///< Уникальный идентификатор ISBN или ISSN.
    bool issued_;               ///< Флаг выдачи издания читателю.
    std::string issuedToCard_;  ///< Номер читательского билета текущего держателя.

public:
    /**
     * @brief Конструктор базового издания с валидацией инвариантов.
     * @param title Название издания (не может быть пустым).
     * @param year Год выпуска (в диапазоне [1; 2100]).
     * @param isbn Уникальный код ISBN или ISSN (не может быть пустым).
     * @throws std::invalid_argument При пустом названии, пустом ISBN или некорректном годе.
     */
    Publication(const std::string& title, int year, const std::string& isbn);

    /**
     * @brief Виртуальный деструктор для корректного полиморфного удаления.
     */
    virtual ~Publication() = default;

    /** @brief Возвращает название издания. @return Константная ссылка на название. */
    const std::string& getTitle() const { return title_; }

    /** @brief Возвращает год выпуска издания. @return Год выпуска. */
    int getYear() const { return year_; }

    /** @brief Возвращает ISBN/ISSN издания. @return Константная ссылка на идентификатор. */
    const std::string& getIsbn() const { return isbn_; }

    /** @brief Проверяет, выдано ли издание читателю. @return true, если издание на руках. */
    virtual bool isIssued() const { return issued_; }

    /** @brief Возвращает номер билета читателя, у которого находится издание. @return Номер билета или пустая строка. */
    virtual const std::string& getIssuedToCard() const { return issuedToCard_; }

    /**
     * @brief Отмечает издание как выданное указанному читателю.
     * @param cardNumber Номер читательского билета.
     * @throws std::runtime_error Если издание уже выдано.
     * @throws std::invalid_argument Если номер билета пуст.
     */
    virtual void markIssued(const std::string& cardNumber);

    /**
     * @brief Отмечает возврат издания в библиотечный фонд.
     * @throws std::runtime_error Если издание не числится выданным.
     */
    virtual void markReturned();

    /**
     * @brief Выводит форматированную информацию об издании в поток.
     * @param os Выходной поток вывода (по умолчанию std::cout).
     */
    virtual void display(std::ostream& os = std::cout) const = 0;

    /**
     * @brief Возвращает строковый тип издания ("Book" или "Magazine").
     * @return Имя типа издания.
     */
    virtual std::string getType() const = 0;

    /**
     * @brief Сериализует состояние издания в текстовую строку формата с разделителем '|'.
     * @return Строковое представление для сохранения в файл.
     */
    virtual std::string serialize() const = 0;
};

#endif // PUBLICATION_H
