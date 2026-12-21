#include "include/daemon.hpp"
#include "include/unix_socket.hpp"
#include <iostream>
#include <string>

int main() {
  unix_socket sock;
  std::string str = "/run/user/1000/mpd/socket";
  sock.connect(str);
  class daemon d(sock);
  d.run();
}
