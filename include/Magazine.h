/**
 * @file Magazine.h
 * @brief Объявление класса Magazine (Журнал).
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-06
 * @version 2.1.0
 */

#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "Publication.h"
#include <string>

/**
 * @brief Класс, описывающий периодическое издание (журнал).
 *
 * Расширяет Publication номером выпуска и периодичностью выхода.
 * @see Publication, PublicationFactory
 */
class Magazine : public Publication {
private:
    int issueNumber_;         ///< Порядковый номер выпуска журнала.
    std::string periodicity_; ///< Периодичность выхода (например, Monthly, Quarterly).

public:
    /**
     * @brief Конструктор журнала.
     * @param title Название журнала.
     * @param year Год выпуска.
     * @param issn Код ISSN.
     * @param issueNumber Номер выпуска (строго больше 0).
     * @param periodicity Периодичность издания (не может быть пустой).
     * @throws std::invalid_argument Если номер выпуска <= 0 или периодичность пуста.
     */
    Magazine(const std::string& title,
             int year,
             const std::string& issn,
             int issueNumber,
             const std::string& periodicity);

    /** @brief Возвращает номер выпуска журнала. @return Номер выпуска. */
    int getIssueNumber() const { return issueNumber_; }

    /** @brief Возвращает периодичность журнала. @return Константная ссылка на строку периодичности. */
    const std::string& getPeriodicity() const { return periodicity_; }

    /** @copydoc Publication::display */
    void display(std::ostream& os = std::cout) const override;

    /** @brief Возвращает тип "Magazine". @return Строка "Magazine". */
    std::string getType() const override { return "Magazine"; }

    /** @copydoc Publication::serialize */
    std::string serialize() const override;
};

#endif // MAGAZINE_H
