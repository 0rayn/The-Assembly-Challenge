#ifndef BOTATO_WEB_SERVER
#define BOTATO_WEB_SERVER

#include <sys/socket.h>
#include "stdio.h"
#include <string.h>
#include "unistd.h"
#include "stdlib.h"
#include <netinet/in.h>
#include <errno.h>
#include <stdbool.h>

#define PORT 1337
#define MAXCONN 128
#define MAX_REQUEST_SIZE 2048

//enums 


// structs

typedef struct s_socket
{
  int socket_fd;
  struct sockaddr_in sock_add;

} t_socket;

typedef struct s_http_request
{
  char uri[256];
  bool keep_alive;

} t_http_request;

typedef struct s_http_response
{
    int status_code;
    char response_headers[1024];
    char body[4096];
    int body_length;
    char full_response[4096];
} t_http_response;

// botato server functions

void init_server(t_socket *_socket);
void handle_conn(t_socket *_socket);
void read_and_parse_request(int sockfd);
void write_response(int sockfd);
int parse_request(char *request, int len, t_http_request *http_request);
void bad_req_response(int sockfd);
void uri_too_long_response(int sockfd);
void handle_get_route(t_http_request *req, t_http_response *resp);
void not_found_response(int sockfd);
void handle_get_route(t_http_request *req, t_http_response *resp);
void build_http_response(t_http_response *resp);

// utils function 

void put_message(int fd, char *err_message);
char	*ft_itoa(int n);

//html pages

char *botato_home_html();
char *botato_about_html();
char *botato_specs_html();
char *botato_mission_html();

#endif



