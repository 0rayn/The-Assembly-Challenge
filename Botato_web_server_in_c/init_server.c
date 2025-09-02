#include "botato_web_server.h"

void init_server(t_socket *_socket)
{
  int socket_fd;
  struct sockaddr_in sock_add;
  int opt = 1;
  
  sock_add = _socket->sock_add;

  // create the socket 
  // int socket(int domain, int type, int protocol);
  socket_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_fd < 0)
  {
    put_message(2, "Error: Scoket creation failed\n");
    exit(1);
  }
  else
    put_message(1, "Socket created succefully \n");

  if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
  {
        put_message(2, "Error: setsockopt failed\n");
        exit(1);
  }
  // init the socket struct
  /*struct sockaddr_in {
       sa_family_t    sin_family;  address family: AF_INET 
       in_port_t      sin_port;    port in network byte order
       struct in_addr sin_addr;    internet address 
  };
   struct in_addr {
    uint32_t       s_addr;      address in network byte order
  };*/
  sock_add.sin_family = AF_INET;

  //htons()
  //To ensure consistency, we convert numbers to network byte order
  //(big-endian) before sending and back to host byte order when receiving.
  sock_add.sin_port = htons(PORT);
  sock_add.sin_addr.s_addr = INADDR_ANY;  // 0.0.0.0
  
  if ((bind(socket_fd, (const struct sockaddr *)&sock_add, sizeof(sock_add))) != 0)
  { 
    put_message(2, "Error: Scoket bind failed\n");
		exit(1); 
	}
  else
    put_message(1, "Socket binded succefully \n");

  //int listen (int sockfd, int backlog) << backlog: the maximum number of pending
  //connections the kernel should queue for the socket.
	if (listen(socket_fd, MAXCONN) != 0)
  {
    put_message(2, "Error: listern syscall failed\n");
		exit(1); 
	}
  _socket->socket_fd = socket_fd;
} 

void handle_conn(t_socket *_socket)
{
  int sock_addrlen;

  sock_addrlen = sizeof(_socket->sock_add);

  while(1)
  {
      int newsockfd = accept(_socket->socket_fd, (struct sockaddr *)&_socket->sock_add,
                             (socklen_t *)&sock_addrlen);
      if (newsockfd < 0)
      {
          put_message(1, "accepting...\n");
          continue;
      }
      put_message(1, "connection accepted\n");
      read_and_parse_request(newsockfd);
      close(newsockfd);
  }
}

  
void read_and_parse_request(int sockfd)
{
  char buffer[2048];
  int bytes;
  t_http_request http_request;
  t_http_response http_response;
  int code_status;

  memset(&http_request, 0, sizeof(http_request));
  memset(&http_response, 0, sizeof(http_response));
  bytes = read(sockfd, buffer, MAX_REQUEST_SIZE);
  if (bytes < 0)
  {
      put_message(2, "Error: read from a socket failed\n");
      return ;
  }
  buffer[bytes] = '\0';
  
  code_status = parse_request(buffer, bytes, &http_request);
  if (code_status == 0)
  {
      handle_get_route(&http_request, &http_response);
      
      if (http_response.status_code == 404)
          not_found_response(sockfd);
      else
      {
          build_http_response(&http_response);
          int write_bytes = write(sockfd, http_response.full_response, 
                                strlen(http_response.full_response));
          if (write_bytes < 0)
              put_message(2, "Error: write to socket failed\n");
      }
  }
  else if (code_status == 400)
      bad_req_response(sockfd);
  else if (code_status == 414)
      uri_too_long_response(sockfd);
}

