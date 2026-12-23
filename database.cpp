#include "include/database.hpp"
#include "include/sqlite_modern_cpp.h"
#include "include/track_info.hpp"
#include <cstdint>
#include <vector>

database::database() {
  sqlite::database db(path);
  db << R"(CREATE TABLE IF NOT EXISTS tracks(
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            title TEXT NOT NULL,
            author TEXT NOT NULL,
            seconds INTEGER NOT NULL,
            date INTEGER NOT NULL);)";
}
bool database::write(track_info &track) {
  sqlite::database db(path);
  db << R"(INSERT INTO tracks(title, author, seconds, date) VALUES(?, ?, ?, ?);)" << track.title << track.author
     << track.seconds << track.date;
  return db.rows_modified();
}

std::vector<track_info> database::read(const std::string &author, const int64_t &date) {
  sqlite::database db(path);
  std::vector<track_info> tracks{};
  db << R"(SELECT title, author, seconds, date FROM tracks WHERE (author == ? OR ? = '*') AND date >= ?)" << author
     << author << date >>
      [&](std::string title, std::string author, int32_t seconds, int64_t date) {
        track_info track(title, author, seconds, date);
        tracks.push_back(track);
      };
  return tracks;
}
