#include "tcp.h"

struct sockaddr_in init_server_addr(const char* server_ip, const int port)
{
	struct sockaddr_in server;
	server.sin_family = AF_INET;
	inet_pton(AF_INET, server_ip, &server.sin_addr);
	server.sin_port = htons(port);
	return server;
}

int init_tcp_socket()
{
	return socket(PF_INET, SOCK_STREAM, 0);
}

