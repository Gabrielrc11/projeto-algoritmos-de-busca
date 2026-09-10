/*!
 * \file searching.cpp
 * Binary search, Linear search, Upper bound, lower bound implementation for an
 * array of integers.
 * \author Selan R. dos Santos and Gabriel H. Rocha de Carvalho
 * \date June 17th, 2021.
 */

#include "searching.hpp"
#include <iostream>

namespace sa {

  /*!
  * Performs a **linear search** for `value` in `[first;last)` and returns a
  * pointer to the location of `value` in the range `[first,last]`, or `last` if
  * no such element is found.
  * \param first Pointer to the begining of the data range.
  * \param last Pointer just past the last element of the data range.
  * \param value The value we are looking for.
  */
  value_type *lsearch(value_type *first, value_type *last, value_type value) {
    while (first != last) {
      if (*first == value) {
        return first;
      }
      ++first;
    }
    return first;
  }

  /*!
  * Performs a **binary search** for `value` in `[first;last)` and returns a
  * pointer to the location of `value` in the range `[first,last]`, or `last` if
  * no such element is found.
  * \note The range **must** be sorted.
  * \param first Pointer to the begining of the data range.
  * \param last Pointer just past the last element of the data range.
  * \param value The value we are looking for.
  */
  value_type *bsearch(value_type *first, value_type *last, value_type value) {
    value_type *left = first;
    value_type *right = last;

    while (left < right) {
      value_type *mid = left + (right - left) / 2;
      if (*mid == value) {
        return mid;
      } else if (*mid < value) {
        left = mid + 1;
      } else {
        right = mid;
      }
    }

    return last;
  }

  /*!
  * Performs a **binary search** for `value` in `[first;last)` and returns a
  * pointer to the location of `value` in the range `[first,last]`, or `last` if
  * no such element is found.
  * \note The range **must** be sorted.
  * \param first Pointer to the begining of the data range.
  * \param last Pointer just past the last element of the data range.
  * \param value The value we are looking for.
  * \param last_last Pointer just past the last element of the data range.
  */
  value_type *my_bsearch_rec(value_type *first, value_type *last, value_type value, value_type *last_last) {
    value_type *left = first;
    value_type *right = last;
    value_type *mid = left + (right - left) / 2;

    if (first >= last) {
      return last_last;
    }

    if (*mid == value) {
      return mid;
    } else if (*mid < value) {
      left = mid + 1;
    } else {
      right = mid;
    }

    if (left < right) {
      return my_bsearch_rec(left, right, value, last_last);
    }

    return last_last;
  }

  /*!
  * Performs a **binary search** for `value` in `[first;last)` and returns a
  * pointer to the location of `value` in the range `[first,last]`, or `last` if
  * no such element is found.
  * \note The range **must** be sorted.
  * \param first Pointer to the begining of the data range.
  * \param last Pointer just past the last element of the data range.
  * \param value The value we are looking for.
  */
  value_type *bsearch_rec(value_type *first, value_type *last, value_type value) {
    return my_bsearch_rec(first, last, value, last);
  }

  /*!
  * Returns a pointer to the first element in the range `[first, last)` that is
  * _not less_  than (i.e. greater or equal to) `value`, or `last` if no such
  * element is found.
  * \note The range **must** be sorted.
  * \param first Pointer to the begining of the data range.
  * \param last Pointer just past the last element of the data range.
  * \param value The value we are looking for.
  */
  value_type *lbound(value_type *first, value_type *last, value_type value) {
    value_type *left = first;
    value_type *right = last;

    while (left < right) {
      value_type *mid = left + (right - left) / 2;
      if (*mid == value) {
        while (*(mid - 1) == value) {
          --mid;
        }
        return mid;
      } else if (*mid < value) {
        left = mid + 1;
      } else {
        right = mid;
      }
    }

    return left;
  }

  /*!
  * Returns a pointer to the first element in the range `[first, last)` that is
  * _greater_  than `value`, or `last` if no such element is found.
  * \note The range **must** be sorted.
  * \param first Pointer to the begining of the data range.
  * \param last Pointer just past the last element of the data range.
  * \param value The value we are looking for.
  */
  value_type *ubound(value_type *first, value_type *last, value_type value) {
    value_type *left = first;
    value_type *right = last;

    while (left < right) {
      value_type *mid = left + (right - left) / 2;
      if (*mid <= value) {
        left = mid + 1;
      } else {
        right = mid;
      }
    }

    return left;
  }

  /*! Ternary search divide the array into three parts and search in the part which may contain the element
    * Returns a pointer to the first element in the range `[first, last)` that is
    * _equal_  to `value`, or `last` if no such element is found.
    * \note The range **must** be sorted.
    * \param first Pointer to the begining of the data range.
    * \param last Pointer just past the last element of the data range.
    * \param value The value we are looking for.
    */
  value_type *tsearch(value_type *first, value_type *last, value_type value) {
    value_type *left = first;
    value_type *right = last;

    while (left < right) {
      value_type mid = (right - left) / 3;
      value_type *mid1 = left + mid;
      value_type *mid2 = right - mid;

      if (*mid1 == value) {
        return mid1;
      } 
      if (*mid2 == value) {
        return mid2;
      } 
      
      if (*mid1 > value) {
        right = mid1;
      } else if (*mid2 < value) {
        left = mid2 + 1;
      } else {
        left = mid1 + 1;
        right = mid2;
      }
    }
    return last;
  }
}
