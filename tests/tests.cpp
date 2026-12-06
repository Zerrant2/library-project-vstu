#include <gtest/gtest.h>
#include "Book.h"
#include "Library.h"
#include "Magazine.h"
#include "Reader.h"
#include <cstdio>
#include <memory>
#include <sstream>
#include <stdexcept>

// ===================== Тесты класса Book =====================

TEST(BookTest, CreateValidBook) {
    Book b("1984", 1949, "978-0451524935", "Orwell", "Dystopia");
    EXPECT_EQ(b.getTitle(), "1984");
    EXPECT_EQ(b.getYear(), 1949);
    EXPECT_EQ(b.getIsbn(), "978-0451524935");
    EXPECT_EQ(b.getAuthor(), "Orwell");
    EXPECT_EQ(b.getGenre(), "Dystopia");
    EXPECT_EQ(b.getType(), "Book");
    EXPECT_FALSE(b.isIssued());
}

TEST(BookTest, BoundaryInvalidArgumentsThrow) {
    // Пустое название
    EXPECT_THROW(Book("", 1949, "ISBN-1", "Orwell", "Dystopia"), std::invalid_argument);
    // Отрицательный год и нулевой год
    EXPECT_THROW(Book("1984", -10, "ISBN-1", "Orwell", "Dystopia"), std::invalid_argument);
    EXPECT_THROW(Book("1984", 0, "ISBN-1", "Orwell", "Dystopia"), std::invalid_argument);
    // Год за верхней границей
    EXPECT_THROW(Book("Future", 2101, "ISBN-1", "Author", "Sci-Fi"), std::invalid_argument);
    // Пустой ISBN / автор / жанр
    EXPECT_THROW(Book("1984", 1949, "", "Orwell", "Dystopia"), std::invalid_argument);
    EXPECT_THROW(Book("1984", 1949, "ISBN-1", "", "Dystopia"), std::invalid_argument);
    EXPECT_THROW(Book("1984", 1949, "ISBN-1", "Orwell", ""), std::invalid_argument);
}

TEST(BookTest, DisplayAndSerializeContainKeyFields) {
    Book b("Clean Code", 2008, "978-0132350884", "Robert Martin", "Software Engineering");
    std::ostringstream oss;
    b.display(oss);
    EXPECT_NE(oss.str().find("Clean Code"), std::string::npos);
    EXPECT_NE(oss.str().find("Robert Martin"), std::string::npos);
    EXPECT_NE(b.serialize().find("BOOK|Clean Code|2008|978-0132350884"), std::string::npos);
}

// ===================== Тесты класса Magazine =====================

TEST(MagazineTest, CreateValidMagazine) {
    Magazine m("IEEE Software", 2025, "0740-7459", 3, "Bimonthly");
    EXPECT_EQ(m.getTitle(), "IEEE Software");
    EXPECT_EQ(m.getYear(), 2025);
    EXPECT_EQ(m.getIsbn(), "0740-7459");
    EXPECT_EQ(m.getIssueNumber(), 3);
    EXPECT_EQ(m.getPeriodicity(), "Bimonthly");
    EXPECT_EQ(m.getType(), "Magazine");
    EXPECT_FALSE(m.isIssued());
}

TEST(MagazineTest, InvalidIssueNumberOrPeriodicityThrows) {
    EXPECT_THROW(Magazine("Nature", 2025, "0028-0836", 0, "Weekly"), std::invalid_argument);
    EXPECT_THROW(Magazine("Nature", 2025, "0028-0836", -5, "Weekly"), std::invalid_argument);
    EXPECT_THROW(Magazine("Nature", 2025, "0028-0836", 1, ""), std::invalid_argument);
}

// ===================== Тесты класса Reader =====================

TEST(ReaderTest, CreateAndManageIssuedList) {
    Reader r("Петров П.П.", "R-100");
    EXPECT_EQ(r.getFullName(), "Петров П.П.");
    EXPECT_EQ(r.getCardNumber(), "R-100");
    EXPECT_TRUE(r.getIssuedIsbns().empty());

    r.addIssuedPublication("ISBN-1");
    EXPECT_TRUE(r.hasPublication("ISBN-1"));
    EXPECT_THROW(r.addIssuedPublication("ISBN-1"), std::runtime_error);

    r.removeIssuedPublication("ISBN-1");
    EXPECT_FALSE(r.hasPublication("ISBN-1"));
    EXPECT_THROW(r.removeIssuedPublication("ISBN-1"), std::runtime_error);
}

TEST(ReaderTest, EmptyFieldsThrow) {
    EXPECT_THROW(Reader("", "R-100"), std::invalid_argument);
    EXPECT_THROW(Reader("Петров П.П.", ""), std::invalid_argument);
}

// ===================== Фикстура для тестов класса Library =====================

class LibraryFixture : public ::testing::Test {
protected:
    Library lib;

    void SetUp() override {
        lib.addPublication(std::make_shared<Book>(
            "1984", 1949, "978-0451524935", "Orwell", "Dystopia"));
        lib.addPublication(std::make_shared<Book>(
            "Design Patterns", 1994, "978-0201633610", "Gamma", "Computer Science"));
        lib.addPublication(std::make_shared<Magazine>(
            "IEEE Software", 2025, "0740-7459", 2, "Bimonthly"));
        lib.addReader(Reader("Иванов И.И.", "R-001"));
        lib.addReader(Reader("Сидорова А.А.", "R-002"));
    }
};

TEST_F(LibraryFixture, AddAndFindPublication) {
    EXPECT_EQ(lib.getPublicationCount(), 3u);
    auto found = lib.findPublication("1984");
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->getTitle(), "1984");
    EXPECT_EQ(found->getType(), "Book");
}

TEST_F(LibraryFixture, AddNullOrDuplicatePublicationThrows) {
    EXPECT_THROW(lib.addPublication(nullptr), std::invalid_argument);
    auto dup = std::make_shared<Book>("Duplicate", 2000, "978-0451524935", "A", "G");
    EXPECT_THROW(lib.addPublication(dup), std::runtime_error);
}

TEST_F(LibraryFixture, AddDuplicateReaderThrows) {
    EXPECT_THROW(lib.addReader(Reader("Другой Читатель", "R-001")), std::runtime_error);
}

TEST_F(LibraryFixture, PartialTitleSearchIsCaseInsensitive) {
    auto results = lib.searchPublications("design");
    ASSERT_EQ(results.size(), 1u);
    EXPECT_EQ(results[0]->getTitle(), "Design Patterns");

    EXPECT_TRUE(lib.searchPublications("nonexistent").empty());
    EXPECT_TRUE(lib.searchPublications("").empty());
}

TEST_F(LibraryFixture, IssueAndReturnPublicationSuccess) {
    lib.issuePublication("978-0451524935", "R-001");
    auto pub = lib.findByIsbn("978-0451524935");
    ASSERT_NE(pub, nullptr);
    EXPECT_TRUE(pub->isIssued());
    EXPECT_EQ(pub->getIssuedToCard(), "R-001");

    const Reader* reader = lib.findReader("R-001");
    ASSERT_NE(reader, nullptr);
    EXPECT_TRUE(reader->hasPublication("978-0451524935"));

    lib.returnPublication("978-0451524935", "R-001");
    EXPECT_FALSE(pub->isIssued());
    EXPECT_FALSE(reader->hasPublication("978-0451524935"));
}

TEST_F(LibraryFixture, IssueAlreadyIssuedPublicationThrows) {
    lib.issuePublication("978-0451524935", "R-001");
    EXPECT_THROW(lib.issuePublication("978-0451524935", "R-002"), std::runtime_error);
}

TEST_F(LibraryFixture, IssueNonExistentPublicationOrReaderThrows) {
    EXPECT_THROW(lib.issuePublication("NO-SUCH-ISBN", "R-001"), std::runtime_error);
    EXPECT_THROW(lib.issuePublication("978-0451524935", "R-999"), std::runtime_error);
}

TEST_F(LibraryFixture, ReturnNotIssuedOrWrongReaderThrows) {
    // Попытка вернуть невыданное издание
    EXPECT_THROW(lib.returnPublication("978-0451524935", "R-001"), std::runtime_error);
    // Выдаём R-001, пытаемся вернуть от имени R-002
    lib.issuePublication("978-0451524935", "R-001");
    EXPECT_THROW(lib.returnPublication("978-0451524935", "R-002"), std::runtime_error);
}

TEST_F(LibraryFixture, SaveAndLoadFromFileRoundTrip) {
    const std::string fname = "build/test_library_save.txt";
    lib.issuePublication("0740-7459", "R-002");
    lib.saveToFile(fname);

    Library loaded;
    loaded.loadFromFile(fname);
    EXPECT_EQ(loaded.getPublicationCount(), 3u);
    EXPECT_EQ(loaded.getReaderCount(), 2u);

    auto mag = loaded.findByIsbn("0740-7459");
    ASSERT_NE(mag, nullptr);
    EXPECT_TRUE(mag->isIssued());
    EXPECT_EQ(mag->getIssuedToCard(), "R-002");
    std::remove(fname.c_str());
}

TEST_F(LibraryFixture, DisplayAndReportOutput) {
    lib.issuePublication("978-0451524935", "R-001");
    std::ostringstream oss;
    lib.displayAllPublications(oss);
    lib.displayAllReaders(oss);
    lib.displayReport(oss);
    std::string text = oss.str();
    EXPECT_NE(text.find("Всего изданий: 3"), std::string::npos);
    EXPECT_NE(text.find("Выдано: 1"), std::string::npos);
}

TEST(LibraryBoundaryTest, MaxPublicationsOverflowThrows) {
    Library bigLib;
    for (int i = 0; i < 1000; ++i) {
        bigLib.addPublication(std::make_shared<Book>(
            "Book " + std::to_string(i), 2020, "ISBN-" + std::to_string(i), "Author", "Genre"));
    }
    EXPECT_EQ(bigLib.getPublicationCount(), 1000u);
    EXPECT_THROW(
        bigLib.addPublication(std::make_shared<Book>("Overflow", 2020, "ISBN-OVER", "A", "G")),
        std::overflow_error);
}
