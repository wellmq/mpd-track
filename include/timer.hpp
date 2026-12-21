#pragma once
#include <chrono>
#include <cstdint>

class timer {
private:
  std::chrono::time_point<std::chrono::steady_clock> start_time;

public:
  void start();
  int32_t elapsed();
  static int64_t get_unix_time();
};
