#include "../../include/manager/BooksManager.hpp"
#include "../../include/utils/Utils.hpp"
#include "../../include/utils/DataPath.hpp"
#include "Key.hpp"
#include <cstring>
#include <iostream>


BooksManager::BooksManager()
    : book_dat_(dataPath("book.dat")),
      book_idx_(dataPath("isbn.idx")),
      name_idx_(dataPath("name.idx")),
      author_idx_(dataPath("author.idx")),
      keyword_idx_(dataPath("keyword.idx")) {}
BooksManager::~BooksManager() = default;

void BooksManager::clear() {
    book_dat_.clear();
    book_idx_.clear();
    name_idx_.clear();
    author_idx_.clear();
    keyword_idx_.clear();
}

void BooksManager::printBook(const Book& book) const {
    std::cout << book.isbn << '\t'
              << book.bookname << '\t'
              << book.author << '\t'
              << book.keyword << '\t'
              << Utils::amountToString(book.price) << '\t'
              << book.stock << '\n';
}

bool BooksManager::findByISBN(const char* isbn, Book &out) const {
    long long index = NULL_BOOK;
    ISBN key(isbn);
    if (!book_idx_.find(key, [&](long long& tgt) {
        index = tgt;
        book_dat_.get(index, out);
    })) return false;
    return true;
}

void BooksManager::selectBook(const char *isbn) {  // isbn 不存在时创建图书
    long long index = NULL_BOOK;
    ISBN key(isbn);
    if (!book_idx_.find(key, [&](long long &tgt){})) {
        Book book{};
        strcpy(book.isbn, isbn);
        long long index = book_dat_.append(book);
        book_idx_.insert(key, index);
    }
}

bool BooksManager::modifyBook(const char *isbn, const Book& new_book) {
    long long index = NULL_BOOK;
    ISBN key(isbn);
    if (!book_idx_.find(key, [&](long long& tgt) {
        index = tgt;
    })) return false;

    Book old_book{};
    book_dat_.get(index, old_book);
    book_dat_.update(index, new_book);

    ISBN old_isbn(old_book.isbn);
    ISBN new_isbn(new_book.isbn);

    book_idx_.erase(old_isbn, index);
    book_idx_.insert(new_isbn, index);

    BookName old_bookname(old_book.bookname);
    BookName new_bookname(new_book.bookname);
    if (!(old_isbn == new_isbn) || !(old_bookname == new_bookname)) {
        name_idx_.erase(old_bookname, index, old_isbn);
        name_idx_.insert(new_bookname, index, new_isbn);
    }

    Author old_author(old_book.author);
    Author new_author(new_book.author);
    if (!(old_isbn == new_isbn) || !(old_author == new_author)) {
        author_idx_.erase(old_author, index, old_isbn);
        author_idx_.insert(new_author, index, new_isbn);
    }

    Keyword old_keyword(old_book.keyword);
    Keyword new_keyword(new_book.keyword);
    if (!(old_isbn == new_isbn) || !(old_keyword == new_keyword)) {
        Utils::forEachKeyword(old_book.keyword, [&](const std::string &word) {
            Keyword old_key(word.c_str());
            keyword_idx_.erase(old_key, index, old_isbn);
        });
        Utils::forEachKeyword(new_book.keyword, [&](const std::string &word) {
            Keyword new_key(word.c_str());
            keyword_idx_.insert(new_key, index, new_isbn);
        });
    }
    return true;
}

bool BooksManager::importBook(const char *isbn, long long quantity) {
    long long index = NULL_BOOK;
    ISBN key(isbn);
    if (!book_idx_.find(key, [&](long long& tgt) {
        index = tgt;
    })) return false;
    Book book{};
    book_dat_.get(index, book);
    book.stock += quantity;
    book_dat_.update(index, book);
    return true;
}

bool BooksManager::buyBook(const char *isbn, long long quantity) {
    long long index = NULL_BOOK;
    ISBN key(isbn);
    if (!book_idx_.find(key, [&](long long& tgt) {
        index = tgt;
    })) return false;
    Book book{};
    book_dat_.get(index, book);
    if (book.stock < quantity) {
        return false;
    }
    book.stock -= quantity;
    book_dat_.update(index, book);
    return true;
}
    
void BooksManager::showByISBN(const char *isbn) const {
    ISBN key(isbn);
    if (!book_idx_.find(key, [&](long long& index) {
        Book book{};
        book_dat_.get(index, book);
        printBook(book);
    })) {
        std::cout << '\n';
        return;
    }
}

void BooksManager::showByBookName(const char *name) const {
    BookName key(name);
    if (!name_idx_.find(key, [&](long long& index) {
        Book book{};
        book_dat_.get(index, book);
        printBook(book);
    })) {
        std::cout << '\n';
        return;
    }
}

void BooksManager::showByAuthor(const char *author) const {
    Author key(author);
    if (!author_idx_.find(key, [&](long long& index) {
        Book book{};
        book_dat_.get(index, book);
        printBook(book);
    })) {
        std::cout << '\n';
        return;
    }
}

void BooksManager::showByKeyword(const char *keyword) const {
    Keyword key(keyword);
    if (!keyword_idx_.find(key, [&](long long& index) {
        Book book{};
        book_dat_.get(index, book);
        printBook(book);
    })) {
        std::cout << '\n';
        return;
    }
}

void BooksManager::showAllBook() const {
    if (!book_idx_.traverseValue([&](long long index) {
        Book book{};
        book_dat_.get(index, book);
        printBook(book);
    })) {
        std::cout << '\n';
    }
}