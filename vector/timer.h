#ifndef TIMER_H
#define TIMER_H

#include <chrono>
#include <iostream>
#include <string>

class ScopedTimer {
public:
  ScopedTimer(const std::string &name)
      : name_(name), start_(std::chrono::steady_clock::now()) {}

  ~ScopedTimer() {
    auto end = std::chrono::steady_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::microseconds>(end - start_)
            .count();
    std::cout << "[PROFILE] " << name_ << ": " << duration << " us\n";
  }

private:
  std::string name_;
  std::chrono::time_point<std::chrono::steady_clock> start_;
};

#define CONCAT_INNER(a, b) a##b
#define CONCAT(a, b) CONCAT_INNER(a, b)

#define PROFILE_SCOPE(name) ScopedTimer CONCAT(timer_, __LINE__)(name)

#endif // TIMER_H