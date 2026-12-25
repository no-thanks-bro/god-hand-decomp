/* The part of the C++ library's <new> that every file of the game includes. */
#ifndef NEW_H
#define NEW_H

class exception {
public:
    exception() {}
    virtual ~exception() {}
    virtual const char *what() const;
};

class bad_alloc : public exception {
public:
    virtual const char *what() const { return "bad_alloc"; }
};

#endif
