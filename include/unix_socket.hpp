#pragma once
#include <string>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

class unix_socket {
private:
  int file_descriptor = -1;

public:
  void connect(std::string &path);
  unix_socket &operator<<(const std::string &str);
  unix_socket &operator>>(std::string &str);
  ~unix_socket();
};
