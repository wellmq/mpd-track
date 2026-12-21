#pragma once
#include "database.hpp"
#include "timer.hpp"
#include "unix_socket.hpp"
#include <cstdint>
#include <string>
#include <tuple>

class daemon {
private:
  std::string last_state = "stop";
  std::string last_title = "";
  std::string last_author = "";
  timer play_timer;
  timer pause_timer;
  int32_t seconds_in_pause = 0;
  unix_socket socket;
  database db{};
  void start();
  void pause();
  void resume();
  void stop();
  void change();
  std::tuple<std::string, std::string, std::string> get_info();
  void write_to_db();

public:
  void run();
  daemon(unix_socket &socket) : socket(socket) {};
};
