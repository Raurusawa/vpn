#include "thread.h"



void* Alloc_IP_Thread(void* arg)
{
	printf("Alloc_IP_Thread running...\n");
	ThreadParams* params = (ThreadParams*)arg;
	int* pParam = (int*)params;
	//struct sockaddr_in* client = *(struct sockaddr_in**)pParam;
	int client_fd = pParam[0];
	uint32_t real_ip = pParam[1];
	free(pParam);
	int nread;
	char packet[40];
	memset(packet, 0, sizeof(packet));
	int ret;
	printf("Alloc_IP_Thread Loop\n");
	while(1) {
		nread = recv(client_fd, packet, sizeof(packet), 0);
		if (nread == 0) {
			close(client_fd);
			break;
		}
		else if (nread < 0) {
			printf("Alloc_IP_Thread: recv failed, errno = %d\n", errno);
		}
		else {
			if (strcmp(REQ_MSG, packet) == 0) {
				ret = alloc_IP(packet, real_ip);
				if (ret < 0) {
					printf("no ip for allocation\n");
					strncpy(packet, "no ip", sizeof(packet));
					send(client_fd, packet, sizeof(packet), 0);
					close(client_fd);
					break;
				}
				else {
					printf("alloc ip:%s\n", packet);
					send(client_fd, packet, sizeof(packet), 0);	
				}
			}
		}
	}
}

void* Alloc_Thread(void* arg)
{
	printf("Alloc_Thread running...\n");
	ThreadParams* params = (ThreadParams*)arg;
	int* pParam = (int*)params;
	int server_fd = pParam[0];
	int back_log = pParam[1];
	int ret;
	int client_fd;
	ThreadParams* newParam;
	struct sockaddr_in client;
	socklen_t client_len = sizeof(struct sockaddr_in);
	ret = listen(server_fd, back_log);
	if (ret < 0) {
		printf("listen failed, errno = %d\n", errno);
		return NULL;
	}
	while (1) {
		client_fd = accept(server_fd, (struct sockaddr*)&client, &client_len);
		if (client_fd < 0) {
			printf("accept failed, errno = %d\n", errno);
			continue;
		}
		newParam = malloc(sizeof(ThreadParams));
		pParam = (int*)newParam;
		//*((struct sockaddr_in**)pParam) = &client;
		pParam[0] = client_fd;
		pParam[1] = client.sin_addr.s_addr;
		start_thread(Alloc_IP_Thread, newParam);
	}

}

pthread_t start_thread(thread_func_t thread_func, ThreadParams* param)
{
	pthread_t my_thread = 0;
	printf("starting thread...\n");
	int ret = pthread_create(&my_thread, NULL, thread_func, (void*)param);
	return my_thread;
}


