#pragma once

#include <functional>
#include "../utils/RecordArray.hpp"
#include "../utils/UnrolledMap.hpp"
#include "../Model.hpp"
#include "../Key.hpp"

class BooksManager {
private:
    RecordArray<Book> book_dat_;
    UnrolledMap<ISBN, long long> isbn_idx_;
    UnrolledMap<Name, ISBN> name_idx_;
    UnrolledMap<Author, ISBN> author_idx_;
    UnrolledMap<Keyword, ISBN> keyword_idx_;

    bool findByISBN(const char *isbn);
    
public:
    BooksManager();
    ~BooksManager();

    void selectBook(const char *isbn); // isbn 不存在时创建图书
    void modifyBook(const char *isbn, const Book& new_book);
    void importBook(const char *isbn, long long quantity);
    void buyBook(const char *isbn, long long quantity);
    
    void showByISBN(const char *isbn) const;
    void showByName(const char *name) const;
    void showByAuthor(const char *author) const;
    void showByKeyword(const char *keyword) const;
    void showAllBook() const;
};

/*
show (-ISBN=[ISBN] | -name="[BookName]" | -author="[Author]" | -keyword="[Keyword]")?
buy [ISBN] [Quantity]
select [ISBN]
modify (-ISBN=[ISBN] | -name="[BookName]" | -author="[Author]" | -keyword="[Keyword]" | -price=[Price])+
import [Quantity] [TotalCost]
*/

