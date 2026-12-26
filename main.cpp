#include "include/launch_params.hpp"
#include "include/stat_viewer.hpp"
#include "include/tracker_daemon.hpp"
#include "include/unix_socket.hpp"
#include <cerrno>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
int main(int argc, char **argv) {
  // parse arguments
  launch_params lp{};
  for (int i = 1; i < argc; i++) {
    errno = 0;
    std::string_view current_arg = argv[i];
    if (current_arg == "-d" || current_arg == "--daemon") {
      lp.daemon = true;
    } else if (current_arg == "-tt" || current_arg == "--track-titles") {
      lp.tracks = true;
      lp.authors = false;
      lp.daemon = false;
    } else if (current_arg == "-ta" || current_arg == "--track-authors") {
      lp.authors = true;
      lp.tracks = false;
      lp.daemon = false;
    } else if (current_arg == "-t" || current_arg == "--top") {
      if (argc - i >= 0) {
        lp.top = std::strtod(argv[++i], nullptr);
        if (errno)
          std::cout << "invalid top value" << std::endl;
      }
    } else if (current_arg == "-l" || current_arg == "--limit") {
      if (argc - i >= 0) {
        lp.limit = std::strtod(argv[++i], nullptr);
        if (errno)
          std::cout << "invalid limit value" << std::endl;
      }
    } else if (current_arg == "-a" || current_arg == "--author") {
      if (argc - i >= 0) {
        lp.author = argv[++i];
      }
    } else if (current_arg == "-m" || current_arg == "--mpd-socket-path") {
      if (argc - i >= 0) {
        lp.mpd_socket_path = argv[++i];
      }
    }
  }
  try {
    if (lp.daemon) {
      unix_socket socket{};
      socket.connect(lp.mpd_socket_path);
      tracker_daemon d(socket);
      d.run();
    }
    stat_viewer sw{};
    if (lp.tracks) {
      sw.print_tracks(lp.author, lp.top, lp.limit);
    } else if (lp.authors) {
      sw.print_authors(lp.author, lp.top, lp.limit);
    }
  } catch (const std::exception &error) {
    std::cerr << error.what() << std::endl;
    return 1;
  }
  return 0;
}
