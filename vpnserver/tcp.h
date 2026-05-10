#ifndef TCP_H
#define TCP_H

#include "def.h"
#include <netinet/in.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

struct sockaddr_in init_server_addr(const char* server_ip, const int port);
int init_tcp_socket();

#endif
