/* The C++ library: basic_string. The text of a string stands behind a header with its length and the number of strings that share it;
   a string that changes takes a copy of its own first. */
#ifndef __BASTRING__
#define __BASTRING__

#include <stl_alloc.h>
#include <std/straits.h>
#include <stl_algobase.h>

extern "C++" {

template <class charT, class traits = string_char_traits<charT>, class Allocator = alloc>
class basic_string {
private:
    struct Rep {
        size_t len, res, ref; /* 0x0 characters, places for them, strings that use it */
        bool selfish;         /* 0xC only for one string */

        charT *data() { return reinterpret_cast<charT *>(this + 1); }
        charT &operator[](size_t s) { return data()[s]; }
        charT *grab() {
            if (selfish) return clone();
            ++ref;
            return data();
        }
        void release() {
            if (--ref == 0) delete this;
        }
        inline static void *operator new(size_t, size_t);
        inline static void operator delete(void *);
        inline static Rep *create(size_t);
        charT *clone();

        inline void copy(size_t, const charT *, size_t);
        inline void move(size_t, const charT *, size_t);
        inline void set(size_t, const charT, size_t);

        inline static bool excess_slop(size_t, size_t);
        inline static size_t frob_size(size_t);

    private:
        Rep &operator=(const Rep &);
    };

public:
    typedef traits traits_type;
    typedef Allocator allocator_type;
    typedef size_t size_type;
    typedef charT &reference;
    typedef charT *iterator;
    typedef const charT *const_iterator;
    static const size_type npos = static_cast<size_type>(-1);

private:
    Rep *rep() const { return reinterpret_cast<Rep *>(dat) - 1; }
    void repup(Rep *p) {
        rep()->release();
        dat = p->data();
    }

public:
    const charT *data() const { return rep()->data(); }
    size_type length() const { return rep()->len; }
    size_type size() const { return rep()->len; }
    size_type capacity() const { return rep()->res; }
    size_type max_size() const { return (npos - 1) / sizeof(charT); }
    bool empty() const { return size() == 0; }

    basic_string &operator=(const basic_string &str) {
        if (&str != this) {
            rep()->release();
            dat = str.rep()->grab();
        }
        return *this;
    }

    explicit basic_string() : dat(nilRep.grab()) {}
    basic_string(const basic_string &str) : dat(str.rep()->grab()) {}
    basic_string(const basic_string &str, size_type pos, size_type n = npos) : dat(nilRep.grab()) { assign(str, pos, n); }
    basic_string(const charT *s, size_type n) : dat(nilRep.grab()) { assign(s, n); }
    basic_string(const charT *s) : dat(nilRep.grab()) { assign(s); }
    basic_string(size_type n, charT c) : dat(nilRep.grab()) { assign(n, c); }

    ~basic_string() { rep()->release(); }

    basic_string &append(const basic_string &str, size_type pos = 0, size_type n = npos) { return replace(length(), 0, str, pos, n); }
    basic_string &append(const charT *s, size_type n) { return replace(length(), 0, s, n); }
    basic_string &append(const charT *s) { return append(s, traits::length(s)); }
    basic_string &append(size_type n, charT c) { return replace(length(), 0, n, c); }

    basic_string &assign(const basic_string &str, size_type pos = 0, size_type n = npos) { return replace(0, npos, str, pos, n); }
    basic_string &assign(const charT *s, size_type n) { return replace(0, npos, s, n); }
    basic_string &assign(const charT *s) { return assign(s, traits::length(s)); }
    basic_string &assign(size_type n, charT c) { return replace(0, npos, n, c); }

    basic_string &operator=(const charT *s) { return assign(s); }
    basic_string &operator=(charT c) { return assign(1, c); }

    basic_string &operator+=(const basic_string &rhs) { return append(rhs); }
    basic_string &operator+=(const charT *s) { return append(s); }
    basic_string &operator+=(charT c) { return append(1, c); }

    basic_string &erase(size_type pos = 0, size_type n = npos) { return replace(pos, n, (size_type)0, (charT)0); }

    basic_string &replace(size_type pos1, size_type n1, const basic_string &str, size_type pos2 = 0, size_type n2 = npos);
    basic_string &replace(size_type pos, size_type n1, const charT *s, size_type n2);
    basic_string &replace(size_type pos, size_type n1, const charT *s) { return replace(pos, n1, s, traits::length(s)); }
    basic_string &replace(size_type pos, size_type n, size_type n1, charT c);

private:
    static charT eos() { return traits::eos(); }
    void unique() {
        if (rep()->ref > 1) alloc(length(), true);
    }
    void selfish() {
        unique();
        rep()->selfish = true;
    }

public:
    charT operator[](size_type pos) const {
        if (pos == length()) return eos();
        return data()[pos];
    }
    reference operator[](size_type pos) {
        selfish();
        return (*rep())[pos];
    }

private:
    void terminate() const { traits::assign((*rep())[length()], eos()); }

public:
    const charT *c_str() const {
        if (length() == 0) return "";
        terminate();
        return data();
    }

    size_type rfind(charT c, size_type pos = npos) const;
    size_type find_last_of(charT c, size_type pos = npos) const { return rfind(c, pos); }

    basic_string substr(size_type pos = 0, size_type n = npos) const { return basic_string(*this, pos, n); }

    int compare(const basic_string &str, size_type pos = 0, size_type n = npos) const;
    int compare(const charT *s, size_type pos, size_type n) const;
    int compare(const charT *s, size_type pos = 0) const { return compare(s, pos, traits::length(s)); }

private:
    void alloc(size_type size, bool save);
    inline bool check_realloc(size_type s) const;

    static Rep nilRep;
    charT *dat; /* 0x0 */
};

template <class charT, class traits, class Allocator>
inline basic_string<charT, traits, Allocator> operator+(const basic_string<charT, traits, Allocator> &lhs, const basic_string<charT, traits, Allocator> &rhs) {
    basic_string<charT, traits, Allocator> str(lhs);
    str.append(rhs);
    return str;
}

template <class charT, class traits, class Allocator>
inline basic_string<charT, traits, Allocator> operator+(const charT *lhs, const basic_string<charT, traits, Allocator> &rhs) {
    basic_string<charT, traits, Allocator> str(lhs);
    str.append(rhs);
    return str;
}

template <class charT, class traits, class Allocator>
inline basic_string<charT, traits, Allocator> operator+(const basic_string<charT, traits, Allocator> &lhs, const charT *rhs) {
    basic_string<charT, traits, Allocator> str(lhs);
    str.append(rhs);
    return str;
}

} // extern "C++"

#include <std/bastring.cc>

#endif
