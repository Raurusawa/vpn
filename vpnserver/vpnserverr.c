#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <libgen.h>
#include <unistd.h>
#include <string.h>

#define PREIP "176.19.1."

int IP_alloc[256];

void init()
{
	memset(IP_alloc, 0, sizeof(IP_alloc));
}

int alloc_ip()
{
	int ip = 0;
	for (int i = 1; i <= 255; i++) {
		if (!IP_alloc[i]) {
			ip = i;
			IP_alloc[i] = 1;
		}
	}
	return 0
}

void free_ip(int subip)
{
	IP_alloc[subip] = 0;
}



int main(int argc, char* argv[])
{
	if (argc <= 2) {
		printf("usage: %s ip_address port_number\n", basename(argv[0]));
		return 1;
	}

	char* ip = argv[1];
	int port = atoi(argv[2]);
	struct sockaddr_in server;
	server.sin_family = AF_INET;
	inet_pton(AF_INET, ip, &server.sin_addr);
	server.sin_port = htons(port);
	
	int sockfd = socket(PF_INET, SOCK_DGRAM, 0);
	struct sockaddr_in client;
	socklen_t client_len = sizeof(struct sockaddr_in);
	char buf[0x1000];
	memset(buf, 0, sizeof(buf));
	int ret = bind(sockfd, (struct sockaddr*)&server, sizeof(server));
	if (ret == -1) {
		printf("bind failed. please check ip and port\n");
		close(sockfd);
		return 1;
	}
	
	//struct ip_mreq mreq;
	//mreq.imr_multiaddr.s_addr=inet_addr("239.255.255.250");
	//mreq.imr_interface.s_addr = htonl(INADDR_ANY);
	//if (setsockopt(sockfd, IPPROTO_IP, IP_ADD_MEMBERSHIP, &mreq, sizeof(mreq)) < 0) {
	//	printf("multi failed\n");
	//	close(sockfd);
	//	return 1;
	//}

	while (1) {
		recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr*)&client, &client_len);
		if (strcmp(buf, "stop") == 0) {	//stop udp server
			break;
		}
		else if (strcmp(buf, "requestip")) {
			
		}
		printf("recieve: %s\n", buf);
	}
	close(sockfd);
	return 0;
}

