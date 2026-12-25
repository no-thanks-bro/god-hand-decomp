/* The C++ library: the comparison of two ranges, element by element. The header <string> brings it into a file.
   The versions for `char` call the templates for `signed char`, so every file with this header has a copy of these two. */
#ifndef __SGI_STL_INTERNAL_ALGOBASE_H
#define __SGI_STL_INTERNAL_ALGOBASE_H

extern "C++" {

template <class InputIter1, class InputIter2>
bool lexicographical_compare(InputIter1 first1, InputIter1 last1, InputIter2 first2, InputIter2 last2) {
    for (; first1 != last1 && first2 != last2; ++first1, ++first2) {
        if (*first1 < *first2) {
            return true;
        }
        if (*first2 < *first1) {
            return false;
        }
    }
    return first1 == last1 && first2 != last2;
}

inline bool lexicographical_compare(const char *first1, const char *last1, const char *first2, const char *last2) {
    return lexicographical_compare((const signed char *)first1, (const signed char *)last1, (const signed char *)first2, (const signed char *)last2);
}

/* less than 0, 0, more than 0, like strcmp */
template <class InputIter1, class InputIter2>
int __lexicographical_compare_3way(InputIter1 first1, InputIter1 last1, InputIter2 first2, InputIter2 last2) {
    while (first1 != last1 && first2 != last2) {
        if (*first1 < *first2) {
            return -1;
        }
        if (*first2 < *first1) {
            return 1;
        }
        ++first1;
        ++first2;
    }
    if (first2 == last2) {
        return !(first1 == last1);
    }
    return -1;
}

inline int __lexicographical_compare_3way(const char *first1, const char *last1, const char *first2, const char *last2) {
    return __lexicographical_compare_3way((const signed char *)first1, (const signed char *)last1, (const signed char *)first2, (const signed char *)last2);
}

} // extern "C++"

#endif
