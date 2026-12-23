#include "include/stat_viewer.hpp"
#include "include/database.hpp"
#include "include/timer.hpp"
#include "include/track_info.hpp"
#include <algorithm>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

constexpr int64_t SECONDS_IN_DAY = 86400;
constexpr int SECONDS_IN_HOUR = 3600;
constexpr int SECONDS_IN_MINUTE = 60;

void stat_viewer::print_tracks(const std::string &author, int &top, const int &term) {
  // forming map
  std::vector<track_info> tracks = get_tracks_vector(author, term);
  std::unordered_map<std::string, int32_t> tracks_map{};
  int32_t seconds_sum = 0;
  for (const track_info &track : tracks) {
    tracks_map[track.author + " - " + track.title] += track.seconds;
    seconds_sum += track.seconds;
  }
  // sorting vector and check specified top N safety
  std::vector<std::pair<std::string, int32_t>> tracks_vector = sort_tracks_map(tracks_map);
  // check that the specified top value does not exceed the number of tracks
  if (tracks_vector.size() < top)
    top = tracks_vector.size();
  int max_title_len = 0;
  for (int i = 0; i < top; i++) {
    if (tracks_vector[i].first.size() > max_title_len)
      max_title_len = tracks_vector[i].first.size();
  }
  // output in console
  std::cout << "top " << top << " tracks for last " << term << " days" << std::endl;
  for (int i = 0; i < top; i++) {
    std::cout << std::left << std::setw(3) << std::to_string(i + 1) + "." << std::left << std::setw(max_title_len)
              << tracks_vector[i].first << std::right << std::setw(15)
              << convert_seconds_to_time_string(tracks_vector[i].second) << std::endl;
    std::cout << "total - " << convert_seconds_to_time_string(seconds_sum) << std::endl;
  }
}
void stat_viewer::print_authors(const std::string &author, int &top, const int &term) {
  // forming map
  std::vector<track_info> tracks = get_tracks_vector(author, term);
  std::unordered_map<std::string, int32_t> tracks_map{};
  int32_t seconds_sum = 0;
  for (const track_info &track : tracks) {
    tracks_map[track.author] += track.seconds;
    seconds_sum += track.seconds;
  }
  // sorting vector and check specified top N safety
  std::vector<std::pair<std::string, int32_t>> tracks_vector = sort_tracks_map(tracks_map);
  // check that the specified top value does not exceed the number of tracks
  if (tracks_vector.size() < top)
    top = tracks_vector.size();
  int max_author_len = 0;
  for (int i = 0; i < top; i++) {
    if (tracks_vector[i].first.size() > max_author_len)
      max_author_len = tracks_vector[i].first.size();
  }
  // output in console
  std::cout << "top " << top << " authors for last " << term << " days" << std::endl;
  for (int i = 0; i < top; i++) {
    std::cout << std::left << std::setw(3) << std::to_string(i + 1) + "." << std::left << std::setw(max_author_len)
              << tracks_vector[i].first << std::right << std::setw(15)
              << convert_seconds_to_time_string(tracks_vector[i].second) << std::endl;
    std::cout << "total - " << convert_seconds_to_time_string(seconds_sum) << std::endl;
  }
}
int64_t stat_viewer::convert_term_to_unix_seconds(const int &term) {
  return timer::get_unix_time() - (SECONDS_IN_DAY * term);
}
std::vector<std::pair<std::string, int32_t>>
stat_viewer::sort_tracks_map(std::unordered_map<std::string, int32_t> &map) {
  std::vector<std::pair<std::string, int32_t>> tracks_vector{map.begin(), map.end()};
  std::sort(tracks_vector.begin(), tracks_vector.end(),
            [](const auto &pair1, const auto &pair2) { return pair1.second > pair2.second; });
  return tracks_vector;
}
std::string stat_viewer::convert_seconds_to_time_string(int32_t seconds) {
  int hours = seconds / SECONDS_IN_HOUR;
  seconds -= hours * SECONDS_IN_HOUR;
  int minutes = seconds / SECONDS_IN_MINUTE;
  seconds -= minutes * SECONDS_IN_MINUTE;
  std::ostringstream oss;
  oss << hours << "h " << minutes << "m " << seconds << "s";
  return oss.str();
}
std::vector<track_info> stat_viewer::get_tracks_vector(const std::string &author, const int &term) {
  int64_t date = convert_term_to_unix_seconds(term);
  std::vector<track_info> tracks = db.read(author, date);
  return tracks;
}
