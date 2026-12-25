/* The C++ library: sort(), and the functions it is made of. */
#ifndef __SGI_STL_INTERNAL_ALGO_H
#define __SGI_STL_INTERNAL_ALGO_H

extern "C++" {

/* the types behind an iterator, given as a null pointer */
template <class T>
inline T *__value_type(const T *) {
    return (T *)0;
}
template <class T>
inline int *__distance_type(const T *) {
    return (int *)0;
}

template <class BidirectionalIter1, class BidirectionalIter2>
inline BidirectionalIter2 copy_backward(BidirectionalIter1 first, BidirectionalIter1 last, BidirectionalIter2 result) {
    for (int n = last - first; n > 0; --n) {
        *--result = *--last;
    }
    return result;
}

template <class ForwardIter1, class ForwardIter2, class T>
inline void __iter_swap(ForwardIter1 a, ForwardIter2 b, T *) {
    T tmp = *a;
    *a = *b;
    *b = tmp;
}

template <class ForwardIter1, class ForwardIter2>
inline void iter_swap(ForwardIter1 a, ForwardIter2 b) {
    __iter_swap(a, b, __value_type(a));
}

/* the one in the middle of three */
template <class T, class Compare>
inline const T &__median(const T &a, const T &b, const T &c, Compare comp) {
    if (comp(a, b)) {
        if (comp(b, c)) {
            return b;
        } else if (comp(a, c)) {
            return c;
        } else {
            return a;
        }
    } else if (comp(a, c)) {
        return a;
    } else if (comp(b, c)) {
        return c;
    } else {
        return b;
    }
}

template <class RandomAccessIter, class Distance, class T, class Compare>
void __push_heap(RandomAccessIter first, Distance holeIndex, Distance topIndex, T value, Compare comp) {
    Distance parent = (holeIndex - 1) / 2;
    while (holeIndex > topIndex && comp(*(first + parent), value)) {
        *(first + holeIndex) = *(first + parent);
        holeIndex = parent;
        parent = (holeIndex - 1) / 2;
    }
    *(first + holeIndex) = value;
}

template <class RandomAccessIter, class Distance, class T, class Compare>
void __adjust_heap(RandomAccessIter first, Distance holeIndex, Distance len, T value, Compare comp) {
    Distance topIndex = holeIndex;
    Distance secondChild = 2 * holeIndex + 2;
    while (secondChild < len) {
        if (comp(*(first + secondChild), *(first + (secondChild - 1)))) {
            secondChild--;
        }
        *(first + holeIndex) = *(first + secondChild);
        holeIndex = secondChild;
        secondChild = 2 * (secondChild + 1);
    }
    if (secondChild == len) {
        *(first + holeIndex) = *(first + (secondChild - 1));
        holeIndex = secondChild - 1;
    }
    __push_heap(first, holeIndex, topIndex, value, comp);
}

template <class RandomAccessIter, class T, class Compare, class Distance>
inline void __pop_heap(RandomAccessIter first, RandomAccessIter last, RandomAccessIter result, T value, Compare comp, Distance *) {
    *result = *first;
    __adjust_heap(first, Distance(0), Distance(last - first), value, comp);
}

template <class RandomAccessIter, class T, class Compare>
inline void __pop_heap_aux(RandomAccessIter first, RandomAccessIter last, T *, Compare comp) {
    __pop_heap(first, last - 1, last - 1, T(*(last - 1)), comp, __distance_type(first));
}

template <class RandomAccessIter, class Compare>
inline void pop_heap(RandomAccessIter first, RandomAccessIter last, Compare comp) {
    __pop_heap_aux(first, last, __value_type(first), comp);
}

template <class RandomAccessIter, class Compare, class T, class Distance>
void __make_heap(RandomAccessIter first, RandomAccessIter last, Compare comp, T *, Distance *) {
    if (last - first < 2) {
        return;
    }
    Distance len = last - first;
    Distance parent = (len - 2) / 2;
    while (true) {
        __adjust_heap(first, parent, len, T(*(first + parent)), comp);
        if (parent == 0) {
            return;
        }
        parent--;
    }
}

template <class RandomAccessIter, class Compare>
inline void make_heap(RandomAccessIter first, RandomAccessIter last, Compare comp) {
    __make_heap(first, last, comp, __value_type(first), __distance_type(first));
}

template <class RandomAccessIter, class Compare>
void sort_heap(RandomAccessIter first, RandomAccessIter last, Compare comp) {
    while (last - first > 1) {
        pop_heap(first, last--, comp);
    }
}

template <class RandomAccessIter, class T, class Compare>
void __partial_sort(RandomAccessIter first, RandomAccessIter middle, RandomAccessIter last, T *, Compare comp) {
    make_heap(first, middle, comp);
    for (RandomAccessIter i = middle; i < last; ++i) {
        if (comp(*i, *first)) {
            __pop_heap(first, middle, i, T(*i), comp, __distance_type(first));
        }
    }
    sort_heap(first, middle, comp);
}

template <class RandomAccessIter, class Compare>
inline void partial_sort(RandomAccessIter first, RandomAccessIter middle, RandomAccessIter last, Compare comp) {
    __partial_sort(first, middle, last, __value_type(first), comp);
}

template <class RandomAccessIter, class T, class Compare>
RandomAccessIter __unguarded_partition(RandomAccessIter first, RandomAccessIter last, T pivot, Compare comp) {
    while (true) {
        while (comp(*first, pivot)) {
            ++first;
        }
        --last;
        while (comp(pivot, *last)) {
            --last;
        }
        if (!(first < last)) {
            return first;
        }
        iter_swap(first, last);
        ++first;
    }
}

const int __stl_threshold = 16;

template <class Size>
inline Size __lg(Size n) {
    Size k;
    for (k = 0; n != 1; n >>= 1) {
        ++k;
    }
    return k;
}

template <class RandomAccessIter, class T, class Size, class Compare>
void __introsort_loop(RandomAccessIter first, RandomAccessIter last, T *, Size depthLimit, Compare comp) {
    while (last - first > __stl_threshold) {
        if (depthLimit == 0) {
            partial_sort(first, last, last, comp);
            return;
        }
        --depthLimit;
        RandomAccessIter cut = __unguarded_partition(first, last, T(__median(*first, *(first + (last - first) / 2), *(last - 1), comp)), comp);
        __introsort_loop(cut, last, (T *)0, depthLimit, comp);
        last = cut;
    }
}

template <class RandomAccessIter, class T, class Compare>
void __unguarded_linear_insert(RandomAccessIter last, T value, Compare comp) {
    RandomAccessIter next = last;
    --next;
    while (comp(value, *next)) {
        *last = *next;
        last = next;
        --next;
    }
    *last = value;
}

template <class RandomAccessIter, class T, class Compare>
inline void __linear_insert(RandomAccessIter first, RandomAccessIter last, T *, Compare comp) {
    T value = *last;
    if (comp(value, *first)) {
        copy_backward(first, last, last + 1);
        *first = value;
    } else {
        __unguarded_linear_insert(last, value, comp);
    }
}

template <class RandomAccessIter, class Compare>
void __insertion_sort(RandomAccessIter first, RandomAccessIter last, Compare comp) {
    if (first == last) {
        return;
    }
    for (RandomAccessIter i = first + 1; i != last; ++i) {
        __linear_insert(first, i, __value_type(first), comp);
    }
}

template <class RandomAccessIter, class T, class Compare>
void __unguarded_insertion_sort_aux(RandomAccessIter first, RandomAccessIter last, T *, Compare comp) {
    for (RandomAccessIter i = first; i != last; ++i) {
        __unguarded_linear_insert(i, T(*i), comp);
    }
}

template <class RandomAccessIter, class Compare>
inline void __unguarded_insertion_sort(RandomAccessIter first, RandomAccessIter last, Compare comp) {
    __unguarded_insertion_sort_aux(first, last, __value_type(first), comp);
}

template <class RandomAccessIter, class Compare>
void __final_insertion_sort(RandomAccessIter first, RandomAccessIter last, Compare comp) {
    if (last - first > __stl_threshold) {
        __insertion_sort(first, first + __stl_threshold, comp);
        __unguarded_insertion_sort(first + __stl_threshold, last, comp);
    } else {
        __insertion_sort(first, last, comp);
    }
}

template <class RandomAccessIter, class Compare>
inline void sort(RandomAccessIter first, RandomAccessIter last, Compare comp) {
    if (first != last) {
        __introsort_loop(first, last, __value_type(first), __lg(last - first) * 2, comp);
        __final_insertion_sort(first, last, comp);
    }
}

} // extern "C++"

#endif
