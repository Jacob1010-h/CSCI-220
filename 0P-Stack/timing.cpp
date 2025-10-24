#include "stack-stage3.h"
#include <chrono>


double time_n_pushes(unsigned n) {
  stack<unsigned> s;
  // get starting clock value
  auto start_time = std::chrono::system_clock::now();
  // do the n pushes
  for (unsigned i = 0; i < n; i++) {
    s.push(i);
  }
  // get ending clock value
  auto stop_time = std::chrono::system_clock::now();
  // compute elapsed time in seconds
  std::chrono::duration<double> elapsed = stop_time - start_time;
  return elapsed.count();
}