#include "../../include/manager/BooksManager.hpp"
#include "../../include/utils/Utils.hpp"
#include "../../include/utils/DataPath.hpp"
#include "Key.hpp"
#include <cstring>
#include <vector>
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

long long BooksManager::findIndex(const char *isbn) const {
    std::vector<long long> index;
    ISBN key(isbn);
    book_idx_.find(key, index);
    if (index.empty()) return NULL_BOOK;
    else return index[0];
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
    long long index = findIndex(isbn);
    if (index == NULL_BOOK) return false;
    book_dat_.get(index, out);
    return true;
}

void BooksManager::selectBook(const char *isbn) {  // isbn 不存在时创建图书
    if (findIndex(isbn) == NULL_BOOK) {
        Book book{};
        strcpy(book.isbn, isbn);
        long long index = book_dat_.append(book);
        ISBN key(isbn);
        book_idx_.insert(key, index);
    }
}

bool BooksManager::modifyBook(const char *isbn, const Book& new_book) {
    long long index = findIndex(isbn);
    if (index == NULL_BOOK) {
        return false;
    }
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
        name_idx_.erase(old_bookname, old_isbn);
        name_idx_.insert(new_bookname, new_isbn);
    }

    Author old_author(old_book.author);
    Author new_author(new_book.author);
    if (!(old_isbn == new_isbn) || !(old_author == new_author)) {
        author_idx_.erase(old_author, old_isbn);
        author_idx_.insert(new_author, new_isbn);
    }

    Keyword old_keyword(old_book.keyword);
    Keyword new_keyword(new_book.keyword);
    if (!(old_isbn == new_isbn) || !(old_keyword == new_keyword)) {
        Utils::forEachKeyword(old_book.keyword, [&](const std::string &word) {
            Keyword old_key(word.c_str());
            keyword_idx_.erase(old_key, old_isbn);
        });
        Utils::forEachKeyword(new_book.keyword, [&](const std::string &word) {
            Keyword new_key(word.c_str());
            keyword_idx_.insert(new_key, new_isbn);
        });
    }
    return true;
}

bool BooksManager::importBook(const char *isbn, long long quantity) {
    long long index = findIndex(isbn);
    if (index == NULL_BOOK) {
        return false;
    }
    Book book{};
    book_dat_.get(index, book);
    book.stock += quantity;
    book_dat_.update(index, book);
    return true;
}

bool BooksManager::buyBook(const char *isbn, long long quantity) {
    long long index = findIndex(isbn);
    if (index == NULL_BOOK) {
        return false;
    }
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
    long long index = findIndex(isbn);
    if (index == NULL_BOOK) {
        std::cout << '\n';
        return;
    }
    Book book{};
    book_dat_.get(index, book);
    printBook(book);
}

void BooksManager::showByBookName(const char *name) const {
    std::vector<ISBN> isbns;
    BookName key_name(name);
    name_idx_.find(key_name, isbns);

    if (isbns.empty()) {
        std::cout << '\n';
        return;
    }
    std::vector<long long> indexs;
    for (auto key : isbns) {
        indexs.push_back(findIndex(key.isbn));
    }
    Book book{};
    for (auto index : indexs) {
        book_dat_.get(index, book);
        printBook(book);
    }
}

void BooksManager::showByAuthor(const char *author) const {
    std::vector<ISBN> isbns;
    Author key_author(author);
    author_idx_.find(key_author, isbns);

    if (isbns.empty()) {
        std::cout << '\n';
        return;
    }
    std::vector<long long> indexs;
    for (auto key : isbns) {
        indexs.push_back(findIndex(key.isbn));
    }
    Book book{};
    for (auto index : indexs) {
        book_dat_.get(index, book);
        printBook(book);
    }
}

void BooksManager::showByKeyword(const char *keyword) const {
    std::vector<ISBN> isbns;
    Keyword key_keyword(keyword);
    keyword_idx_.find(key_keyword, isbns);

    if (isbns.empty()) {
        std::cout << '\n';
        return;
    }
    std::vector<long long> indexs;
    for (auto key : isbns) {
        indexs.push_back(findIndex(key.isbn));
    }
    Book book{};
    for (auto index : indexs) {
        book_dat_.get(index, book);
        printBook(book);
    }
}

void BooksManager::showAllBook() const {
    std::vector<long long> indexs;
    book_idx_.traverseValue([&](long long index) {
        Book book{};
        book_dat_.get(index, book);
        printBook(book);
    });
}