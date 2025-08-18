#ifndef BOTATO_WEB_SERVER
#define BOTATO_WEB_SERVER

#include <sys/socket.h>
#include "stdio.h"
#include "unistd.h"
#include "stdlib.h"
#include <netinet/in.h>
#include <errno.h>

#define PORT 1337

void init_server();

#endif


