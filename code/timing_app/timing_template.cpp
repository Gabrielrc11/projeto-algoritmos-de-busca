/*!
 * This is a template code to demonstrate how to measure runtime of part of your
 * code. I'm using the chrono C++ library.
 * @date September 8th, 2020.
 * @author Selan
 */

#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "searching.hpp"

int main() {
  std::cout << "Init\n";

  std::ofstream timing_file("timing-data.csv");
  timing_file << "size\talgorithm\tms\n";

  for (sa::value_type i = 0; i < 6; ++i) {
    for (size_t size = 1000; size <= 10000000; size += 200000) {
      std::vector<sa::value_type> vec(size);

      for (sa::value_type i = 0; i < size; ++i) {
        vec[i] = i;
      }

      sa::value_type target = -1;
      std::string algorithm;

      std::chrono::time_point<std::chrono::steady_clock> start;
      std::chrono::time_point<std::chrono::steady_clock> end;

      if (i == 0) {
        algorithm = "linear_search";
        start = std::chrono::steady_clock::now();
        for (sa::value_type reps = 0; reps < 10000; ++reps) {
          sa::lsearch(vec.data(), vec.data() + vec.size(), target);
        }
        end = std::chrono::steady_clock::now();
      } else if (i == 1) {
        algorithm = "binary_search";
        start = std::chrono::steady_clock::now();
        for (sa::value_type reps = 0; reps < 10000; ++reps) {
          sa::bsearch(vec.data(), vec.data() + vec.size(), target);
        }
        end = std::chrono::steady_clock::now();
      } else if (i == 2) {
        algorithm = "binary_search_recursive";
        start = std::chrono::steady_clock::now();
        for (sa::value_type reps = 0; reps < 10000; ++reps) {
          sa::bsearch_rec(vec.data(), vec.data() + vec.size(), target);
        }
        end = std::chrono::steady_clock::now();
      } else if (i == 3) {
        algorithm = "upper_bound";
        start = std::chrono::steady_clock::now();
        for (sa::value_type reps = 0; reps < 10000; ++reps) {
          sa::ubound(vec.data(), vec.data() + vec.size(), target);
        }
        end = std::chrono::steady_clock::now();
      } else if (i == 4) {
        algorithm = "lower_bound";
        start = std::chrono::steady_clock::now();
        for (sa::value_type reps = 0; reps < 10000; ++reps) {
          sa::lbound(vec.data(), vec.data() + vec.size(), target);
        }
        end = std::chrono::steady_clock::now();
      } else {
        algorithm = "ternary_search";
        start = std::chrono::steady_clock::now();
        for (sa::value_type reps = 0; reps < 10000; ++reps) {
          sa::tsearch(vec.data(), vec.data() + vec.size(), target);
        }
        end = std::chrono::steady_clock::now();
      }

      std::chrono::duration<double> diff = end - start;
      const double total_ms = std::chrono::duration<double, std::milli>(diff).count();
      const double ms = total_ms / 10000;
      timing_file << size << '\t' << algorithm << '\t' << ms << '\n';
      timing_file.flush();
    }
  }

  std::cout << "Done\n";

  return EXIT_SUCCESS;
}
