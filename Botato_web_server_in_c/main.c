#include "botato_web_server.h"

int main()
{
  t_socket _socket;

  init_server(&_socket);
  handle_conn(&_socket);

  return (0);
}
