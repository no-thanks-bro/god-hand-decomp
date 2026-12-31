/* The C++ library: copies of a range. */
#ifndef __SGI_STL_INTERNAL_COPY_H
#define __SGI_STL_INTERNAL_COPY_H

#include <stl_iterator.h>
#include <string.h>
#include <type_traits.h>

extern "C++" {

/* from the first to the last; what can be copied as memory is copied at once */
template <class T>
inline T *__copy_trivial(const T *first, const T *last, T *result) {
    memmove(result, first, sizeof(T) * (last - first));
    return result + (last - first);
}

template <class RandomAccessIter, class OutputIter, class Distance>
inline OutputIter __copy(RandomAccessIter first, RandomAccessIter last, OutputIter result, random_access_iterator_tag, Distance *) {
    for (Distance n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}

template <class T>
inline T *__copy_aux(T *first, T *last, T *result, __true_type) {
    return __copy_trivial(first, last, result);
}

template <class T>
inline T *__copy_aux(T *first, T *last, T *result, __false_type) {
    typedef typename iterator_traits<T *>::iterator_category category;
    typedef typename iterator_traits<T *>::difference_type distance;
    return __copy(first, last, result, category(), (distance *)0);
}

template <class T>
inline T *copy(T *first, T *last, T *result) {
    typedef typename __type_traits<T>::has_trivial_assignment_operator trivial;
    return __copy_aux(first, last, result, trivial());
}

/* from the last to the first; result is the end of the copy */
template <class T>
inline T *__copy_backward_trivial(const T *first, const T *last, T *result) {
    const int n = last - first;
    memmove(result - n, first, sizeof(T) * n);
    return result - n;
}

template <class RandomAccessIter, class BidirectionalIter, class Distance>
inline BidirectionalIter __copy_backward(RandomAccessIter first, RandomAccessIter last, BidirectionalIter result, random_access_iterator_tag, Distance *) {
    for (Distance n = last - first; n > 0; --n) {
        *--result = *--last;
    }
    return result;
}

template <class T>
inline T *__copy_backward_aux(T *first, T *last, T *result, __true_type) {
    return __copy_backward_trivial(first, last, result);
}

template <class T>
inline T *__copy_backward_aux(T *first, T *last, T *result, __false_type) {
    typedef typename iterator_traits<T *>::iterator_category category;
    typedef typename iterator_traits<T *>::difference_type distance;
    return __copy_backward(first, last, result, category(), (distance *)0);
}

template <class T>
inline T *copy_backward(T *first, T *last, T *result) {
    typedef typename __type_traits<T>::has_trivial_assignment_operator trivial;
    return __copy_backward_aux(first, last, result, trivial());
}

} // extern "C++"

#endif
