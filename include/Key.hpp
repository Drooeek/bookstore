#pragma once

#include <cstring>

struct UserID {
    char userid[31] = {};
    bool operator<(const UserID &o) const {
        return std::strcmp(userid, o.userid) < 0;
    }
    bool operator==(const UserID &o) const {
        return std::strcmp(userid, o.userid) == 0;
    }

    UserID(const char* src) {
        std::strcpy(userid, src);
    }
};
struct ISBN {
    char isbn[21] = {};
    bool operator<(const ISBN &o) const {
        return std::strcmp(isbn, o.isbn) < 0;
    }
    bool operator==(const ISBN &o) const {
        return std::strcmp(isbn, o.isbn) == 0;
    }

    ISBN(const char* src) {
        std::strcpy(isbn, src);
    }
};
struct Name {
    char name[61] = {};
    bool operator<(const Name &o) const {
        return std::strcmp(name, o.name) < 0;
    }
    bool operator==(const Name &o) const {
        return std::strcmp(name, o.name) == 0;
    }

    Name(const char* src) {
        std::strcpy(name, src);
    }
};
struct Author {
    char author[61] = {};
    bool operator<(const Author &o) const {
        return std::strcmp(author, o.author) < 0;
    }
    bool operator==(const Author &o) const {
        return std::strcmp(author, o.author) == 0;
    }

    Author(const char* src) {
        std::strcpy(author, src);
    }
};
struct Keyword {
    char keyword[61] = {};
    bool operator<(const Keyword &o) const {
        return std::strcmp(keyword, o.keyword) < 0;
    }
    bool operator==(const Keyword &o) const {
        return std::strcmp(keyword, o.keyword) == 0;
    }

    Keyword(const char* src) {
        std::strcpy(keyword, src);
    }
};
