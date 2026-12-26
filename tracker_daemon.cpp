#include "include/tracker_daemon.hpp"
#include "include/player_info.hpp"
#include "include/timer.hpp"
#include "include/track_info.hpp"
#include "include/unix_socket.hpp"
#include <stdexcept>
#include <string>

void tracker_daemon::start() {
  play_timer = timer{};
  play_timer.start();
  seconds_in_pause = 0;
}
void tracker_daemon::pause() {
  last_state = "pause";
  pause_timer = timer{};
  pause_timer.start();
}
void tracker_daemon::resume() {
  last_state = "play";
  seconds_in_pause += pause_timer.elapsed();
}
void tracker_daemon::stop() {
  last_state = "stop";
  write_to_db();
}
player_info tracker_daemon::get_info() {
  std::string response;
  socket << "currentsong\n" >> response;
  std::string title = get_value_by_key(response, "Title: ");
  std::string author = get_value_by_key(response, "Artist: ");
  socket << "status\n" >> response;
  std::string state = get_value_by_key(response, "state: ");
  return player_info(title, author, state);
}
std::string tracker_daemon::get_value_by_key(const std::string &response, std::string key) {
  if (response.size() <= 3)
    return "";
  int value_start = response.find(key) + key.length();
  int value_end = response.find("\n", value_start);
  return response.substr(value_start, value_end - value_start);
}
void tracker_daemon::change() {
  player_info player_info_ = get_info();
  // track change
  if ((last_state == "play" || last_state == "pause" || last_state == "stop") && player_info_.state == "play" &&
      (player_info_.title != last_title || player_info_.author != last_author)) {
    if (last_state == "pause") {
      resume();
    }
    if (last_state != "stop") {
      write_to_db();
    }
    start();
    last_state = player_info_.state;
    last_title = player_info_.title;
    last_author = player_info_.author;
  }
  // pause
  else if (last_state == "play" && player_info_.state == "pause") {
    pause();
  }
  // resume
  else if (last_state == "pause" && player_info_.state == "play") {
    resume();
  } else if ((last_state == "play" || last_state == "pause") && player_info_.state == "stop") {
    if (last_state == "pause")
      seconds_in_pause += pause_timer.elapsed();
    stop();
    last_title = "";
    last_author = "";
  }
}
void tracker_daemon::write_to_db() {
  if (last_title.empty() || last_author.empty())
    return;
  track_info track(last_title, last_author, play_timer.elapsed() - seconds_in_pause, timer::get_unix_time());
  db.write(track);
}
void tracker_daemon::run() {
  std::string response;
  socket >> response;
  if (response.find("OK MPD") == std::string::npos)
    throw std::runtime_error("mpd doesnt response");
  change();
  while (true) {
    socket << "idle player\n";
    socket >> response;
    if (response.find("changed") == std::string::npos)
      return;
    change();
  }
}
