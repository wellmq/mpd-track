#pragma once
#include <string>

class launch_params {
public:
  bool daemon = false;                                       // -d, --daemon
  bool tracks = true;                                        // -tt, -track-titles
  bool authors = false;                                      // -ta, -track-authors
  int top = 10;                                              // -t, --top
  int limit = 7;                                             // -l, --limit // in days
  std::string author = "*";                                  // -a, --author
  std::string mpd_socket_path = "/run/user/1000/mpd/socket"; // -m, --mpd-socket-path
};
