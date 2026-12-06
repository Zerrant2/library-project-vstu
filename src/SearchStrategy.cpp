#include "SearchStrategy.h"
#include "Book.h"
#include "PublicationDecorator.h"
#include <algorithm>
#include <cctype>

namespace {

std::string toLowerCopy(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

const Publication* unwrapPublication(const Publication* pub) {
    while (auto dec = dynamic_cast<const PublicationDecorator*>(pub)) {
        pub = dec->getWrapped().get();
    }
    return pub;
}

} // namespace

bool SearchByTitle::matches(const Publication& pub, const std::string& query) const {
    if (query.empty()) {
        return false;
    }
    return toLowerCopy(pub.getTitle()).find(toLowerCopy(query)) != std::string::npos;
}

bool SearchByAuthor::matches(const Publication& pub, const std::string& query) const {
    if (query.empty()) {
        return false;
    }
    const auto* book = dynamic_cast<const Book*>(unwrapPublication(&pub));
    if (!book) {
        return false;
    }
    return toLowerCopy(book->getAuthor()).find(toLowerCopy(query)) != std::string::npos;
}

bool SearchByYear::matches(const Publication& pub, const std::string& query) const {
    if (query.empty()) {
        return false;
    }
    return std::to_string(pub.getYear()) == query;
}

bool SearchByGenre::matches(const Publication& pub, const std::string& query) const {
    if (query.empty()) {
        return false;
    }
    const auto* book = dynamic_cast<const Book*>(unwrapPublication(&pub));
    if (!book) {
        return false;
    }
    return toLowerCopy(book->getGenre()).find(toLowerCopy(query)) != std::string::npos;
}
