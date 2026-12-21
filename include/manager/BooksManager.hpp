#pragma once

#include "../utils/RecordArray.hpp"
#include "../utils/UnrolledMap.hpp"
#include "../Model.hpp"
#include "../Key.hpp"

class BooksManager {
private:
    static constexpr long long NULL_BOOK = -1;

    RecordArray<Book> book_dat_;
    UnrolledMap<ISBN, long long> book_idx_;
    UnrolledMap<BookName, ISBN> name_idx_;
    UnrolledMap<Author, ISBN> author_idx_;
    UnrolledMap<Keyword, ISBN> keyword_idx_;

    long long findIndex(const char *isbn) const;
    void printBook(const Book& book) const ;
    
public:
    BooksManager();
    ~BooksManager();

    bool findByISBN(const char* isbn, Book &out) const;

    void selectBook(const char *isbn); // isbn 不存在时创建图书
    bool modifyBook(const char *isbn, const Book& new_book);
    bool importBook(const char *isbn, long long quantity);
    bool buyBook(const char *isbn, long long quantity);
    
    void showByISBN(const char *isbn) const;
    void showByBookName(const char *name) const;
    void showByAuthor(const char *author) const;
    void showByKeyword(const char *keyword) const;
    void showAllBook() const;

    void clear();
};

