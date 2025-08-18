#include "botato_web_server.h"

void init_server( void )
{
  int socket_fd;
  struct sockaddr_in sock_add;

  // create the socket 
  // int socket(int domain, int type, int protocol);
  socket_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_fd)
  {
    write (2, "Error: Socket creation failed \n", 31);
    exit(1);
  }
  else
    write (1, "Socket created succefully \n", 27);

  // init the socket struct
  sock_add.sin_family = AF_INET;  
  sock_add.sin_addr.s_addr = INADDR_ANY;  
  sock_add.sin_port = htons(PORT);
}
