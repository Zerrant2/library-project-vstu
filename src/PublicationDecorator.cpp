#include "PublicationDecorator.h"
#include <stdexcept>

PublicationDecorator::PublicationDecorator(std::shared_ptr<Publication> wrapped)
    : Publication(wrapped ? wrapped->getTitle() : "Invalid",
                  wrapped ? wrapped->getYear() : 2000,
                  wrapped ? wrapped->getIsbn() : "INVALID"),
      wrapped_(std::move(wrapped)) {
    if (!wrapped_) {
        throw std::invalid_argument("Декоратор не может оборачивать пустой указатель");
    }
}

void PublicationDecorator::display(std::ostream& os) const {
    wrapped_->display(os);
}

RareBookDecorator::RareBookDecorator(std::shared_ptr<Publication> wrapped)
    : PublicationDecorator(std::move(wrapped)) {}

void RareBookDecorator::display(std::ostream& os) const {
    os << "[РЕДКОЕ ИЗДАНИЕ] ";
    wrapped_->display(os);
}

NewArrivalDecorator::NewArrivalDecorator(std::shared_ptr<Publication> wrapped)
    : PublicationDecorator(std::move(wrapped)) {}

void NewArrivalDecorator::display(std::ostream& os) const {
    os << "[НОВИНКА] ";
    wrapped_->display(os);
}
