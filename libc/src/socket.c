#include <sys/socket.h>

#include "espos/lib.h"

typedef struct
{
    int domain;
    int type;
    int protocol;
} socket_args;

typedef struct
{
    int sockfd;
    struct sockaddr *addr;
    socklen_t addrlen;
} connect_args;


int socket(int domain, int type, int protocol)
{
    socket_args sa = { .domain = domain, .type = type, .protocol = protocol };
    return do_syscall(SYSCALL_SOCKET, &sa);
}

int connect(int sockfd, const struct sockaddr *addr, socklen_t addrlen)
{
    connect_args ca = { .sockfd = sockfd, .addr = (struct sockaddr *)addr, .addrlen = addrlen };
    return do_syscall(SYSCALL_CONNECT, &ca);
}