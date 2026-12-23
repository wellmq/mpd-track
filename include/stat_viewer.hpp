#pragma once
#include "database.hpp"
#include "track_info.hpp"
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>
class stat_viewer {
private:
  database db{};
  int64_t convert_term_to_unix_seconds(const int &term);
  std::string convert_seconds_to_time_string(int32_t seconds);
  std::vector<track_info> get_tracks_vector(const std::string &author, const int &term);
  std::vector<std::pair<std::string, int32_t>> sort_tracks_map(std::unordered_map<std::string, int32_t> &map);

public:
  void print_tracks(const std::string &author, int &top, const int &term);
  void print_authors(const std::string &author, int &top, const int &term);
};
