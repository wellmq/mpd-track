#pragma once
#include <cstdint>
#include <string>

class track_info {
public:
  std::string title;
  std::string author;
  int32_t seconds = 0;
  int64_t date = 0;
  track_info(std::string title, std::string author, int32_t seconds, int64_t date)
      : title(title), author(author), seconds(seconds), date(date) {};
};
