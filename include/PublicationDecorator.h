#ifndef PUBLICATION_DECORATOR_H
#define PUBLICATION_DECORATOR_H

#include "Publication.h"
#include <memory>
#include <string>

// Структурный паттерн Decorator — динамическое расширение вывода издания
class PublicationDecorator : public Publication {
protected:
    std::shared_ptr<Publication> wrapped_;

public:
    explicit PublicationDecorator(std::shared_ptr<Publication> wrapped);

    const std::shared_ptr<Publication>& getWrapped() const { return wrapped_; }

    void display(std::ostream& os = std::cout) const override;
    std::string getType() const override { return wrapped_->getType(); }
    std::string serialize() const override { return wrapped_->serialize(); }
};

class RareBookDecorator : public PublicationDecorator {
public:
    explicit RareBookDecorator(std::shared_ptr<Publication> wrapped);
    void display(std::ostream& os = std::cout) const override;
};

class NewArrivalDecorator : public PublicationDecorator {
public:
    explicit NewArrivalDecorator(std::shared_ptr<Publication> wrapped);
    void display(std::ostream& os = std::cout) const override;
};

#endif // PUBLICATION_DECORATOR_H
