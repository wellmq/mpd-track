#pragma once
#include "database.hpp"
#include "player_info.hpp"
#include "timer.hpp"
#include "unix_socket.hpp"
#include <cstdint>
#include <string>

class tracker_daemon {
private:
  std::string last_state = "stop";
  std::string last_title = "";
  std::string last_author = "";
  timer play_timer;
  timer pause_timer;
  int32_t seconds_in_pause = 0;
  unix_socket &socket;
  database db{};
  void start();
  void pause();
  void resume();
  void stop();
  void change();
  player_info get_info();
  std::string get_value_by_key(const std::string &response, std::string key);
  void write_to_db();

public:
  void run();
  tracker_daemon(unix_socket &socket) : socket(socket) {};
};
