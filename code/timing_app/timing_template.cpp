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
      auto start = std::chrono::steady_clock::now();

      if (i == 0) {
        algorithm = "linear_search";
        sa::lsearch(vec.data(), vec.data() + vec.size(), target);
      } else if (i == 1) {
        algorithm = "binary_search";
        sa::bsearch(vec.data(), vec.data() + vec.size(), target);
      } else if (i == 2) {
        algorithm = "binary_search_recursive";
        sa::bsearch_rec(vec.data(), vec.data() + vec.size(), target);
      } else if (i == 3) {
        algorithm = "upper_bound";
        sa::ubound(vec.data(), vec.data() + vec.size(), target);
      } else if (i == 4) {
        algorithm = "lower_bound";
        sa::lbound(vec.data(), vec.data() + vec.size(), target);
      } else {
        algorithm = "tree_search";
        sa::tsearch(vec.data(), vec.data() + vec.size(), target);
      }

      std::chrono::time_point<std::chrono::steady_clock> end = std::chrono::steady_clock::now();
      std::chrono::duration<double> diff = end - start;
      const double ms = std::chrono::duration<double, std::milli>(diff).count();
      timing_file << size << '\t' << algorithm << '\t' << ms << '\n';
      timing_file.flush();
    }
  }

  std::cout << "Done\n";

  return EXIT_SUCCESS;
}
