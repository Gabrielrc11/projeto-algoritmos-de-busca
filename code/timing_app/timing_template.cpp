/*!
 * This is a template code to demonstrate how to measure runtime of part of your
 * code. I'm using the chrono C++ library.
 * @date September 8th, 2020.
 * @author Selan
 */

#include <chrono>
#include <iostream>
#include <vector>
#include "searching.hpp"

int main() {
  for (sa::value_type i = 0; i < 6; ++i) {
    for (size_t size = 1000; size <= 10000000; size += 200000) {
      std::cout << ">>> Size: " << size << " <<<\n";
      std::vector<sa::value_type> vec(size);

      for (sa::value_type i = 0; i < size; ++i) {
        vec[i] = i;
      }

      sa::value_type target = -1;

      std::cout
          << ">>> STARTING computation that needs timing, please WAIT.... <<<\n";
      auto start = std::chrono::steady_clock::now();
      //================================================================================

      // >>>>>>>>  Put the code that needs timing here  <<<<<<<<<<<< //
      if (i == 0) {
        std::cout << ">>> Linear Search <<<\n";
        sa::value_type *result = sa::lsearch(vec.data(), vec.data() + vec.size(), target);
      } else if (i == 1) {
        std::cout << ">>> Binary Search <<<\n";
        sa::value_type *result = sa::bsearch(vec.data(), vec.data() + vec.size(), target);
      } else if (i == 2) {
        std::cout << ">>> Binary Search Recursive <<<\n";
        sa::value_type *result = sa::bsearch_rec(vec.data(), vec.data() + vec.size(), target);
      } else if (i == 3) {
        std::cout << ">>> Upper Bound <<<\n";
        sa::value_type *result = sa::ubound(vec.data(), vec.data() + vec.size(), target);
      } else if (i == 4) {
        std::cout << ">>> Lower Bound <<<\n";
        sa::value_type *result = sa::lbound(vec.data(), vec.data() + vec.size(), target);
      } else if (i == 5) { 
        std::cout << ">>> Tree Search <<<\n";
        sa::value_type *result = sa::tsearch(vec.data(), vec.data() + vec.size(), target);
      }

      //================================================================================
      std::chrono::time_point<std::chrono::steady_clock> end =
          std::chrono::steady_clock::now();
      std::cout << ">>> ENDING computation that needs timing <<<\n";

      // Store the time difference between start and end
      //  auto diff = end - start;
      std::chrono::duration<double> diff = end - start;

      // Milliseconds (10^-3)
      std::cout << "\t\t>>> "
                << std::chrono::duration<double, std::milli>(diff).count() << " ms"
                << std::endl;

      // Nanoseconds (10^-9)
      std::cout << "\t\t>>> "
                << std::chrono::duration<double, std::nano>(diff).count() << " ns"
                << std::endl;

      // Seconds
      auto diff_sec = std::chrono::duration_cast<std::chrono::seconds>(diff);
      std::cout << "\t\t>>> " << diff_sec.count() << " s" << std::endl;
    }
  }

  return EXIT_SUCCESS;
}
