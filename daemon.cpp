#include "include/daemon.hpp"
#include "include/timer.hpp"
#include "include/track_info.hpp"
#include "include/unix_socket.hpp"
#include <stdexcept>
#include <string>
#include <tuple>

void daemon::start() {
  play_timer = timer{};
  play_timer.start();
  seconds_in_pause = 0;
}
void daemon::pause() {
  last_state = "pause";
  pause_timer = timer{};
  pause_timer.start();
}
void daemon::resume() {
  last_state = "play";
  seconds_in_pause += pause_timer.elapsed();
}
void daemon::stop() {
  last_state = "stop";
  write_to_db();
}
std::tuple<std::string, std::string, std::string> daemon::get_info() {
  std::string response;
  socket << "currentsong\n" >> response;
  int title_start = response.find("Title: ") + 7;
  int title_end = response.find("\n", title_start);
  std::string title = response.substr(title_start, title_end - title_start);
  int author_start = response.find("Artist: ") + 8;
  int author_end = response.find("\n", author_start);
  std::string author = response.substr(author_start, author_end - author_start);
  response.clear();
  socket << "status\n" >> response;
  int state_start = response.find("state: ") + 7;
  int state_end = response.find("\n", state_start);
  std::string state = response.substr(state_start, state_end - state_start);
  return std::tuple(state, title, author);
}
void daemon::change() {
  std::tuple<std::string, std::string, std::string> player_info = get_info();
  std::string state = std::get<0>(player_info);
  std::string title = std::get<1>(player_info);
  std::string author = std::get<2>(player_info);
  // track change
  if ((last_state == "play" || last_state == "pause" || last_state == "stop") && state == "play" &&
      (title != last_title || author != last_author)) {
    if (last_state == "pause") {
      resume();
    }
    if (last_state != "stop") {
      write_to_db();
    }
    start();
    last_state = state;
    last_title = title;
    last_author = author;
  }
  // pause
  if (last_state == "play" && std::get<0>(player_info) == "pause") {
    pause();
  }
  // resume
  if (last_state == "pause" && std::get<0>(player_info) == "play") {
    resume();
  }
  if ((last_state == "play" || last_state == "pause") && std::get<0>(player_info) == "stop") {
    if (last_state == "pause")
      seconds_in_pause += pause_timer.elapsed();
    stop();
    last_title = "";
    last_author = "";
  }
}
void daemon::write_to_db() {
  track_info track(last_title, last_author, play_timer.elapsed() - seconds_in_pause, timer::get_unix_time());
  db.write(track);
}
void daemon::run() {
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
