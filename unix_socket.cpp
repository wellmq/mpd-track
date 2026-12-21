#include "include/unix_socket.hpp"
#include <cerrno>
#include <cstring>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

void unix_socket::connect(std::string &path) {
  file_descriptor = socket(AF_UNIX, SOCK_STREAM, 0);
  if (file_descriptor == -1)
    throw std::runtime_error(std::strerror(errno));
  sockaddr_un addr{};
  addr.sun_family = AF_UNIX;
  std::strcpy(addr.sun_path, path.data());
  if (::connect(file_descriptor, (sockaddr *)&addr, sizeof(addr)) == -1) {
    int err = errno;
    close(file_descriptor);
    file_descriptor = -1;
    throw std::runtime_error(std::strerror(err));
  };
}

unix_socket &unix_socket::operator<<(const std::string &str) {
  if (file_descriptor < 0)
    throw std::runtime_error("socket not open");
  int sent = 0;
  while (sent < str.length()) {
    int sent_now = send(file_descriptor, str.data() + sent, str.length() - sent, 0);
    if (sent_now <= 0) {
      int err = errno;
      close(file_descriptor);
      file_descriptor = -1;
      throw std::runtime_error(std::strerror(err));
    }
    sent += sent_now;
  }
  return *this;
}

unix_socket &unix_socket::operator>>(std::string &str) {
  if (file_descriptor < 0)
    throw std::runtime_error("socket not open");
  str.clear();
  char buf[4096];
  while (str.find("OK\n") == std::string::npos && str.find("OK MPD") == std::string::npos) {
    int read_now = recv(file_descriptor, buf, sizeof(buf), 0);
    if (read_now <= 0) {
      int err = errno;
      close(file_descriptor);
      file_descriptor = -1;
      throw std::runtime_error(std::strerror(err));
    }
    str.append(buf, read_now);
  }
  return *this;
}

unix_socket::~unix_socket() {
  if (file_descriptor >= 0)
    close(file_descriptor);
}
