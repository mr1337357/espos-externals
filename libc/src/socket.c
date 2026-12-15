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

typedef struct
{
    int fd;
    int level;
    int option_name;
    void *option_value;
    socklen_t *option_len;
} sockopt_args;

int socket(int domain, int type, int protocol)
{
    socket_args sa = { .domain = domain, .type = type, .protocol = protocol };
    return do_syscall(SYSCALL_SOCKET, &sa);
}

int setsockopt(int socket, int level, int option_name, const void *option_value, socklen_t option_len)
{
    sockopt_args sa = { .fd = socket, .level = level, .option_name = option_name, .option_value = (void *)option_value, .option_len = &option_len};
    return do_syscall(SYSCALL_SETSOCKOPT, &sa);
}

int getsockopt(int socket, int level, int option_name, void *restrict option_value, socklen_t *restrict option_len)
{
    sockopt_args sa = { .fd = socket, .level = level, .option_name = option_name, .option_value = (void *)option_value, .option_len = option_len};
    return do_syscall(SYSCALL_SETSOCKOPT, &sa);
}

int connect(int sockfd, const struct sockaddr *addr, socklen_t addrlen)
{
    connect_args ca = { .sockfd = sockfd, .addr = (struct sockaddr *)addr, .addrlen = addrlen };
    return do_syscall(SYSCALL_CONNECT, &ca);
}