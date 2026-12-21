#pragma once
#include <string>

class player_info {
public:
  std::string title;
  std::string author;
  std::string state;
  player_info(const std::string &title, const std::string &author, const std::string &state)
      : title(title), author(author), state(state) {};
};
