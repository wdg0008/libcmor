/*!
 * \file sort.h
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \brief Sorting algorithms and related utilities
 * \version 0.1
 * \date 2026-12-06
 * \warning Currently uses recursive algorithms, bottom-up solution soon (TM)
 * 
 * \copyright Copyright (c) 2026
 * 
 */

#ifndef SORT_H
#define SORT_H

#include <stddef.h>
#include <stdint.h>
#include "metamacros.h"

#define GM_SWAP_DECLARE(T) void swap_##T(T* a, T* b);

    TYPE_ITERATOR(GM_SWAP_DECLARE) // Declare swap functions

#undef GM_SWAP_DECLARE

/*!
 * \brief Generic macro to swap two variables of the same type.
 * \warning Do not call this on two variables of different types!
 * 
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2025-09-04
 */
#define swap(a, b) _Generic((a), \
    TYPE_PTR_TABLE(swap) \
)(a, b)

#define QUICK_SORT_DECLARE(T) \
    void QuickSort_##T(T data[], int start, int stop);

    TYPE_ITERATOR(QUICK_SORT_DECLARE) // Declare quicksort functions

#undef QUICK_SORT_DECLARE

/*!
 * \brief Generic macro to perform quicksort on an array.
 * \remark This sorts the array in place using recursvie function calls.
 * \warning Be careful with array bounds! Total length is irrelevant.
 * 
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2025-09-04
 */
#define QuickSort(data, start, stop) _Generic((data), \
    TYPE_PTR_TABLE(QuickSort) \
)(data, start, stop)

#define PARTITION_DECLARE(T) \
    int partition_##T(T data[], int leftend, int rightend);

    TYPE_ITERATOR(PARTITION_DECLARE) // Declare partition functions

#undef PARTITION_DECLARE

/*!
 * \brief Generic macro to partition an array for quicksort.
 * \remark This is called internally by QuickSort; you should not need to call it directly.
 * 
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2025-09-04
 */
#define partition(data, leftend, rightend) _Generic((data), \
    TYPE_PTR_TABLE(partition) \
)(data, leftend, rightend)

#define MERGE_SORT_DECLARE(T) \
    void MergeSort_##T(T A[], int left, int right, T temp[]);

    TYPE_ITERATOR(MERGE_SORT_DECLARE) // Declare merge sort functions)

#undef MERGE_SORT_DECLARE

/*!
 * \brief Generic macro to perform merge sort on an array.
 * \remark This sorts the array in place using recursvie function calls.
 * 
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2025-09-04
 */
#define MergeSort(A, left, right, temp) _Generic((A), \
    TYPE_PTR_TABLE(MergeSort) \
)(A, left, right, temp)

#define MERGE_DECLARE(T) \
    void merge_##T(T A[], int left, int leftend, int right, int rightend, T temp[]);

    TYPE_ITERATOR(MERGE_DECLARE) // Declare merge functions

#undef MERGE_DECLARE

/*!
 * \brief Generic macro to merge two sorted subarrays.
 * \remark Called internally by MergeSort.
 * 
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2025-09-04
 */
#define merge(A, left, leftend, right, rightend, temp) _Generic((A), \
    TYPE_PTR_TABLE(merge) \
)(A, left, leftend, right, rightend, temp)

#endif