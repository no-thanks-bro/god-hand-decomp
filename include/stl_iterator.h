/* The C++ library: the types behind an iterator, given as a null pointer, and its kind. */
#ifndef __SGI_STL_INTERNAL_ITERATOR_H
#define __SGI_STL_INTERNAL_ITERATOR_H

extern "C++" {

struct input_iterator_tag {};
struct forward_iterator_tag : public input_iterator_tag {};
struct bidirectional_iterator_tag : public forward_iterator_tag {};
struct random_access_iterator_tag : public bidirectional_iterator_tag {};

template <class Iterator>
struct iterator_traits {
    typedef typename Iterator::iterator_category iterator_category;
    typedef typename Iterator::value_type value_type;
    typedef typename Iterator::difference_type difference_type;
};

template <class T>
struct iterator_traits<T *> {
    typedef random_access_iterator_tag iterator_category;
    typedef T value_type;
    typedef int difference_type;
};

template <class T>
struct iterator_traits<const T *> {
    typedef random_access_iterator_tag iterator_category;
    typedef T value_type;
    typedef int difference_type;
};

template <class Iter>
inline typename iterator_traits<Iter>::iterator_category __iterator_category(const Iter &) {
    typedef typename iterator_traits<Iter>::iterator_category category;
    return category();
}

template <class Iter>
inline typename iterator_traits<Iter>::value_type *__value_type(const Iter &) {
    return static_cast<typename iterator_traits<Iter>::value_type *>(0);
}

template <class Iter>
inline typename iterator_traits<Iter>::difference_type *__distance_type(const Iter &) {
    return static_cast<typename iterator_traits<Iter>::difference_type *>(0);
}

} // extern "C++"

#endif
