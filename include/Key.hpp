#pragma once

#include <cstring>

struct UserID {
    char userid[31] = {};
    bool operator<(const UserID &o) const {
        return strcmp(userid, o.userid) < 0;
    }
    bool operator==(const UserID &o) const {
        return strcmp(userid, o.userid) == 0;
    }

    UserID() = default;
    UserID(const char* src) {
        strcpy(userid, src);
    }
};
struct ISBN {
    char isbn[21] = {};
    bool operator<(const ISBN &o) const {
        return strcmp(isbn, o.isbn) < 0;
    }
    bool operator==(const ISBN &o) const {
        return strcmp(isbn, o.isbn) == 0;
    }

    ISBN() = default;
    ISBN(const char* src) {
        strcpy(isbn, src);
    }
};
struct BookName {
    char bookname[241] = {};
    bool operator<(const BookName &o) const {
        return strcmp(bookname, o.bookname) < 0;
    }
    bool operator==(const BookName &o) const {
        return strcmp(bookname, o.bookname) == 0;
    }

    BookName() = default;
    BookName(const char* src) {
        strcpy(bookname, src);
    }
};
struct Author {
    char author[241] = {};
    bool operator<(const Author &o) const {
        return strcmp(author, o.author) < 0;
    }
    bool operator==(const Author &o) const {
        return strcmp(author, o.author) == 0;
    }

    Author() = default;
    Author(const char* src) {
        strcpy(author, src);
    }
};
struct Keyword {
    char keyword[241] = {};
    bool operator<(const Keyword &o) const {
        return strcmp(keyword, o.keyword) < 0;
    }
    bool operator==(const Keyword &o) const {
        return strcmp(keyword, o.keyword) == 0;
    }

    Keyword() = default;
    Keyword(const char* src) {
        strcpy(keyword, src);
    }
};
