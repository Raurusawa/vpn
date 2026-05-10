OBJS = vpnserver.o udp.o tcp.o thread.o map.o
CFLAGS += -g -O0
vpnserver:$(OBJS)
	gcc -o $@ $^ -lpthread
	rm *.o
%.o: %.c
	gcc -c $<

