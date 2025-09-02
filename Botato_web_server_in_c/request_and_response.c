#include "botato_web_server.h"

int parse_request(char *request, int len, t_http_request *http_request)
{
  char *uri_start;
  char *uri_end;
  int uri_len;
  char *version_start;

  if (len < 16)
    return (400);

  if (strncmp(request, "GET ", 4) != 0)
    return (400);
  uri_start = request + 4;
  uri_end = strchr(uri_start, ' ');
    
  if (!uri_end)
     return (400);

  uri_len = uri_end - uri_start;

  if (uri_len >= 255)
    return (414);
  
  strncpy(http_request->uri, uri_start, uri_len);
  http_request->uri[uri_len] = '\0';
  
  version_start = uri_end + 1;
    
  if (strncmp(version_start, "HTTP/1.1\r\n", 10) != 0 &&
      strncmp(version_start, "HTTP/1.0\r\n", 10) != 0)
  {
    put_message(2, "Invalid or missing HTTP version\n");
    return (400);
  }

  return (0);
}

void bad_req_response(int sockfd)
{
  int bytes;

  char *bad_request = "HTTP/1.1 400 Bad Request\r\n"
                            "Content-Type: text/html\r\n"
                            "Content-Length: 96\r\n"
                            "Connection: close\r\n\r\n"
                            "<html><body><h1>400 Bad Request</h1><p>Only GET requests are supported</p></body></html>";

  bytes = write(sockfd, bad_request, strlen(bad_request));
  if (bytes < 0)
  {
      put_message(2, "Error: write to socket failed\n");
      return ;
  }
}

void uri_too_long_response(int sockfd)
{
  int bytes;

  char *uri_too_long = "HTTP/1.1 414 URI Too Long\r\n"
                               "Content-Type: text/html\r\n"
                               "Content-Length: 130\r\n"
                               "Connection: close\r\n\r\n"
                               "<html><body><h1>414 URI Too Long</h1><p>The requested URL is too long for this server to process.</p></body></html>";

  bytes = write(sockfd, uri_too_long, strlen(uri_too_long));
  if (bytes < 0)
  {
      put_message(2, "Error: write to socket failed\n");
      return ;
  }
}

void not_found_response(int sockfd)
{
  int bytes;

  char *not_found = "HTTP/1.1 404 Not Found\r\n"
                    "Content-Type: text/html\r\n"
                    "Content-Length: 89\r\n"
                    "Connection: close\r\n\r\n"
                    "<html><body><h1>404 Not Found</h1><p>The requested resource was not found.</p></body></html>";

  bytes = write(sockfd, not_found, strlen(not_found));
  if (bytes < 0)
  {
      put_message(2, "Error: write to socket failed\n");
      return ;
  }
}

void handle_get_route(t_http_request *req, t_http_response *resp)
{

    resp->status_code = 200;
    if (strcmp(req->uri, "/") == 0)
        strcpy(resp->body, botato_home_html());
    else if (strcmp(req->uri, "/about") == 0)
        strcpy(resp->body, botato_about_html());
    else if (strcmp(req->uri, "/specs") == 0)
        strcpy(resp->body, botato_specs_html());
    else if (strcmp(req->uri, "/mission") == 0)
        strcpy(resp->body, botato_mission_html());
    else
        resp->status_code = 404;

    resp->body_length = strlen(resp->body);
    printf(" this is it %d", resp->body_length);
}

void build_http_response(t_http_response *resp)
{
    memset(resp->full_response, 0, sizeof(resp->full_response));

    strcat(resp->response_headers, "Server: botato-server/1.0\r\n");
    strcat(resp->response_headers, "Content-Type: text/html\r\n");
    strcat(resp->response_headers, "Content-Length: ");
    strcat(resp->response_headers, ft_itoa(resp->body_length));
    strcat(resp->response_headers,"\r\n"); 
    strcat(resp->response_headers, "Connection: close\r\n");
    strcat(resp->response_headers,"\r\n"); 

    strcat(resp->full_response, "HTTP/1.1 200 OK\r\n");
    strcat(resp->full_response, resp->response_headers);
    strcat(resp->full_response, resp->body);   
}

