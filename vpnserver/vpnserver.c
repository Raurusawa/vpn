#include "vpnserver.h"

int main(int argc, char* argv[])
{
	if (argc <= 2) {
		printf("usage: %s server_ip port_number\n", basename(argv[0]));
		return 1;
	}
	printf("recieve argus: %s %s\n", argv[1], argv[2]);
	char* ip = argv[1];
	int port = atoi(argv[2]);
	struct sockaddr_in local_IP;	
	int ret;
	//init udp socket
	struct sockaddr_in server = init_udp_socket(ip, port);
	int udp_fd = socket(PF_INET, SOCK_DGRAM, 0);
	if (udp_fd < 0) {
		perror("create udp_fd failed\n");
		return 1;
	}
	if (bind(udp_fd, (struct sockaddr*)&server, sizeof(server)) < 0) {
		printf("bind udp_fd failed, errno = %d\n", errno);
		close(udp_fd);
		return 1;
	}
	//init tcp socket
	int tcp_fd = init_tcp_socket();
	if (tcp_fd < 0) {
		printf("create tcp_fd failed\n");
		close(udp_fd);
		return 1;
	}
	if (bind(tcp_fd, (struct sockaddr*)&server, sizeof(server)) < 0) {
		printf("bind tcp_fd failed, errno = %d\n", errno);
		close(udp_fd);
		close(tcp_fd);
		return 1;
	}
	printf("create thread to connect with clients using tcp\n");
	//create thread to connect with clients using tcp
	ThreadParams Param;
	int* pParam = (int*)&Param;
	pParam[0] = tcp_fd;
	pParam[1] = BACK_LOG;
	ret = start_thread(Alloc_Thread, (void*)&Param);
	if (ret == 0) {
		printf("start Alloc_Thread failed\n");
		close(udp_fd);
		return 1;
	}
	//udp loop
	printf("udp loop\n");
	int nread;
	struct sockaddr_in client;
	socklen_t client_len = sizeof(struct sockaddr_in);
	char packet[MAX_UDPPACK_SIZE];
	struct iphdr* iph;
	uint32_t virtual_ip;
	uint32_t real_ip;
	char buf[40];
	while(1) {
		printf("recvfrom...\n");
		nread = recvfrom(udp_fd, packet, sizeof(packet), 0, (struct sockaddr*)&client, &client_len);
		if (nread < 0) {
			printf("recvfrom client failed, errno = %d\n", errno);
			continue;
		}
		iph = (struct iphdr*)packet;
		//recognize ipv4 packet
		if (nread >= (int)sizeof(struct iphdr) && iph->version == 4) {
			//read virtual ip from iph and get real ip

			virtual_ip = iph->daddr;
			real_ip = get_realIP(virtual_ip);
			client.sin_port = htons(CLIENT_PORT);
			client.sin_addr.s_addr = real_ip;
			inet_ntop(AF_INET, &real_ip, buf, sizeof(buf));
			printf("send to %s\n", buf);
			sendto(udp_fd, packet, nread, 0, (struct sockaddr*)&client, sizeof(struct sockaddr_in));
		}
	}
	return 0;
}
