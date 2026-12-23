#pragma once
#include "track_info.hpp"
#include <vector>

class database {
private:
  std::string path = "mpd-track_tracks.db";

public:
  database();
  bool write(track_info &track);
  std::vector<track_info> read(const std::string &author, const int64_t &date);
};
