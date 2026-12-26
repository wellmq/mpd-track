#pragma once
#include "track_info.hpp"
#include <vector>

const std::string HOME = std::getenv("HOME");
const std::string FILE_NAME = "mpd-track_tracks.db";
const std::string PATH = HOME + "/.local/share/";

class database {
public:
  database();
  bool write(track_info &track);
  std::vector<track_info> read(const std::string &author, int64_t date);
};
