#include "include/daemon.hpp"
#include "include/launch_params.hpp"
#include "include/stat_viewer.hpp"
#include "include/unix_socket.hpp"
#include <iostream>
#include <string>

int main() {
  /*
  unix_socket sock;
  std::string str = "/run/user/1000/mpd/socket";
  sock.connect(str);
  tracker_daemon d(sock);
  d.run();
*/
  stat_viewer sv{};
  int top = 5;
  sv.print_authors("*", top, 3);
}
