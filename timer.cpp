#include "include/timer.hpp"
#include <chrono>
#include <cstdint>

void timer::start() { start_time = std::chrono::steady_clock::now(); }
int32_t timer::elapsed() {
  return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - start_time).count();
};
int64_t timer::get_unix_time() {
  return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}
