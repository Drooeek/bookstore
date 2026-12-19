#include "../../include/manager/BooksManager.hpp"
#include "../../include/utils/Error.hpp"
#include "../../include/utils/Utils.hpp"
#include <cstring>
#include <vector>
#include <iostream>

BooksManager::BooksManager()
    : book_dat_("book.dat"),
      book_idx_("isbn.idx"),
      author_idx_("author.idx"),
      keyword_idx_("keyword.idx") {}
BooksManager::~BooksManager() = default;

long long BooksManager::findIndex(const char *isbn) const {
    std::vector<long long> index;
    ISBN key(isbn);
    book_idx_.find(key, index);
    if (index.empty()) return NULL_BOOK;
    else return index[0];
}

void BooksManager::printBook(const Book& book) {
    std::cout << book.isbn << '\t'
              << book.name << '\t'
              << book.author << '\t'
              << book.keyword << '\t'
              << book.price << '\t'
              << book.stock << '\n';
}

void BooksManager::selectBook(const char *isbn) {  // isbn 不存在时创建图书
    if (findIndex(isbn) == NULL_BOOK) {
        Book book{};
        std::strcpy(book.isbn, isbn);
        long long index = book_dat_.append(book);
        ISBN key(isbn);
        book_idx_.insert(key, index);
    }
}

void BooksManager::modifyBook(const char *isbn, const Book& new_book) {
    long long index = findIndex(isbn);
    if (index == NULL_BOOK) {
        throw Error("book not found");
    }
    Book old_book{};
    book_dat_.get(index, old_book);

    ISBN old_isbn(old_book.isbn);
    ISBN new_isbn(new_book.isbn);

    book_dat_.erase(index);
    book_idx_.erase(old_isbn, index);

    long long new_index = book_dat_.append(new_book);
    book_idx_.insert(new_isbn, new_index);

    if (!(old_isbn == new_isbn)) {

        Name old_name(old_book.name);
        Name new_name(new_book.name);
        name_idx_.erase(old_name, old_isbn);
        name_idx_.insert(new_name, new_isbn);

        Author old_author(old_book.author);
        Author new_author(new_book.author);
        author_idx_.erase(old_author, old_isbn);
        author_idx_.insert(new_author, new_isbn);

        Utils util;
        util.forEachKeyword(old_book.keyword, [&](const std::string &word) {
            Keyword old_key(word.c_str());
            keyword_idx_.erase(old_key, old_isbn);
        });
        util.forEachKeyword(new_book.keyword, [&](const std::string &word) {
            Keyword new_key(word.c_str());
            keyword_idx_.insert(new_key, new_isbn);
        });
    }
}

void BooksManager::importBook(const char *isbn, long long quantity) {
    long long index = findIndex(isbn);
    if (index == NULL_BOOK) {
        throw Error("book not found");
    }
    Book book{};
    book_dat_.get(index, book);
    book.stock += quantity;
    book_dat_.update(index, book);
}
void BooksManager::buyBook(const char *isbn, long long quantity) {
    long long index = findIndex(isbn);
    if (index == NULL_BOOK) {
        throw Error("book not found");
    }
    Book book{};
    book_dat_.get(index, book);
    if (book.stock < quantity) {
        throw Error("understock");
    }
    book.stock -= quantity;
    book_dat_.update(index, book);
}
    
void BooksManager::showByISBN(const char *isbn) const {

}
void BooksManager::showByName(const char *name) const {
    std::vector<ISBN> isbn;
    Name key_name(name);
    name_idx_.find(key_name, isbn);

    if (isbn.empty()) {
        std::cout << '\n';
        return;
    }

    std::vector<long long> index;
    for (auto key : isbn) {
        index.push_back(findIndex(key.isbn));
    }
}
void BooksManager::showByAuthor(const char *author) const {

}
void BooksManager::showByKeyword(const char *keyword) const {

}
void BooksManager::showAllBook() const {

}