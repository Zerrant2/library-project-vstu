/**
 * @file Reader.h
 * @brief Объявление класса Reader (Читатель).
 * @author Калюжный А.О. (гр. САПР-2.4)
 * @date 2026-12-06
 * @version 2.1.0
 */

#ifndef READER_H
#define READER_H

#include <iostream>
#include <string>
#include <vector>

/**
 * @brief Класс, представляющий зарегистрированного читателя библиотеки.
 *
 * Хранит ФИО, уникальный номер читательского билета и перечень ISBN/ISSN
 * изданий, находящихся на руках у читателя.
 * @see Library
 */
class Reader {
private:
    std::string fullName_;                  ///< ФИО читателя.
    std::string cardNumber_;                ///< Уникальный номер читательского билета.
    std::vector<std::string> issuedIsbns_;  ///< Список ISBN/ISSN выданных изданий.

public:
    /**
     * @brief Конструктор читателя.
     * @param fullName ФИО читателя (не может быть пустым).
     * @param cardNumber Номер читательского билета (не может быть пустым).
     * @throws std::invalid_argument При пустом ФИО или пустом номере билета.
     */
    Reader(const std::string& fullName, const std::string& cardNumber);

    /** @brief Возвращает ФИО читателя. @return Константная ссылка на ФИО. */
    const std::string& getFullName() const { return fullName_; }

    /** @brief Возвращает номер читательского билета. @return Константная ссылка на номер билета. */
    const std::string& getCardNumber() const { return cardNumber_; }

    /** @brief Возвращает список ISBN/ISSN изданий на руках. @return Константная ссылка на вектор кодов. */
    const std::vector<std::string>& getIssuedIsbns() const { return issuedIsbns_; }

    /**
     * @brief Добавляет издание в список выданных читателю.
     * @param isbn Код ISBN/ISSN издания.
     * @throws std::runtime_error Если издание уже числится за читателем.
     */
    void addIssuedPublication(const std::string& isbn);

    /**
     * @brief Удаляет издание из списка выданных при возврате.
     * @param isbn Код ISBN/ISSN возвращаемого издания.
     * @throws std::runtime_error Если данное издание не выдавалось этому читателю.
     */
    void removeIssuedPublication(const std::string& isbn);

    /**
     * @brief Проверяет наличие издания у читателя.
     * @param isbn Код ISBN/ISSN.
     * @return true, если издание находится у читателя.
     */
    bool hasPublication(const std::string& isbn) const;

    /**
     * @brief Выводит карточку читателя в поток вывода.
     * @param os Выходной поток (по умолчанию std::cout).
     */
    void display(std::ostream& os = std::cout) const;

    /**
     * @brief Сериализует данные читателя в строку формата с разделителем '|'.
     * @return Строка для сохранения в файл.
     */
    std::string serialize() const;
};

#endif // READER_H
