#ifndef GAME_INLINE_NEW_H
#define GAME_INLINE_NEW_H
// Exceptions of the C++ library header <new>, which the game does not use.

class exception {
public:
    virtual ~exception() {}
    virtual const char* what() const { return typeName; }

private:
    const char* typeName;
};

class bad_alloc : public exception {
public:
    virtual const char* what() const { return "bad_alloc"; }
};

#endif
