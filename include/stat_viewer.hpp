#pragma once
#include "database.hpp"
#include "track_info.hpp"
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>
class stat_viewer {
private:
  using tracks_map_t = std::unordered_map<std::string, int32_t>;
  using tracks_vector_t = std::vector<std::pair<std::string, int32_t>>;

  database db{};
  int64_t convert_term_to_unix_seconds(int term);
  std::string convert_seconds_to_time_string(int32_t seconds);
  std::vector<track_info> get_tracks_vector(const std::string &author, int term);
  tracks_vector_t sort_tracks_map(tracks_map_t &map);
  void print_statistic(tracks_map_t &map, std::string s, int seconds_sum, int top, int term);

public:
  void print_tracks(const std::string &author, int top, int term);
  void print_authors(const std::string &author, int top, int term);
};
