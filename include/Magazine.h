#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "Publication.h"
#include <string>

// Класс «Журнал» — наследник Publication
class Magazine : public Publication {
private:
    int issueNumber_;
    std::string periodicity_;

public:
    Magazine(const std::string& title,
             int year,
             const std::string& issn,
             int issueNumber,
             const std::string& periodicity);

    int getIssueNumber() const { return issueNumber_; }
    const std::string& getPeriodicity() const { return periodicity_; }

    void display(std::ostream& os = std::cout) const override;
    std::string getType() const override { return "Magazine"; }
    std::string serialize() const override;
};

#endif // MAGAZINE_H
