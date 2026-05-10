#include "map.h"

Map Maps[MAPTAB_SIZE];

uint32_t get_realIP(uint32_t virtual_IP)
{
	for (int i = 1; i < MAPTAB_SIZE; i++) {
		if (virtual_IP == Maps[i].virtual_IP) {
			return Maps[i].real_IP;
		}
	}
	return 0;
}

int alloc_IP(char* buf, uint32_t real_ip)
{
	struct in_addr addr;
	for (int i = 1; i < MAPTAB_SIZE; i++) {
		if (!Maps[i].real_IP) {
			Maps[i].real_IP = real_ip;
			sprintf(buf, "%s.%d", SUBNET_PRE, i);
			inet_pton(AF_INET, buf, &addr);
			Maps[i].virtual_IP = addr.s_addr;
			//printf("alloc ip:%s\n", buf);
			return 0;
		}
	}
	return -1;
}

int free_IP()
{

}
