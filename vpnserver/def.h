#ifndef DEF_H
#define DEF_H

#include <stdio.h>

#define SUBNET_PRE "176.19.1"
#define SUBNET_ADDR "176.19.1.0" //subnet
#define TUN_NETMASK "255.255.255.0"
#define MAX_UDPPACK_SIZE 1472 //mtu
#define REQ_MSG "request ip" //request ip msg
#define MAPTAB_SIZE 256 //size of map table
#define CLIENT_PORT 12345
#define BACK_LOG 5

#define die(msg) do {perror(msg); exit(EXIT_FAILURE);} while (0)

#endif
