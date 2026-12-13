//!! I VIBECODED THIS
// IF YOU DONT LIKE VIBECODE THEN WRITE YOUR OWN NC
/*
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <poll.h>

#define BUF_SIZE 1024

static int start_server(const char *port) {
    struct addrinfo hints = {0}, *res, *rp;
    int listen_fd = -1, client_fd = -1, opt = 1;

    hints.ai_family = AF_UNSPEC;     // IPv4 or IPv6
    hints.ai_socktype = SOCK_STREAM; // TCP
    hints.ai_flags = AI_PASSIVE;     // Bind to all interfaces

    if (getaddrinfo(NULL, port, &hints, &res) != 0) {
        perror("getaddrinfo");
        return -1;
    }

    for (rp = res; rp != NULL; rp = rp->ai_next) {
        listen_fd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (listen_fd < 0) continue;

        setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

        if (bind(listen_fd, rp->ai_addr, rp->ai_addrlen) == 0) break;

        close(listen_fd);
        listen_fd = -1;
    }
    freeaddrinfo(res);

    if (listen_fd < 0 || listen(listen_fd, 1) < 0) {
        perror("bind/listen");
        if (listen_fd >= 0) close(listen_fd);
        return -1;
    }

    client_fd = accept(listen_fd, NULL, NULL);
    close(listen_fd); // Only handle a single connection

    if (client_fd < 0) perror("accept");
    return client_fd;
}

static int start_client(const char *host, const char *port) {
    struct addrinfo hints = {0}, *res, *rp;
    int sock_fd = -1;

    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    if (getaddrinfo(host, port, &hints, &res) != 0) {
        perror("getaddrinfo");
        return -1;
    }

    for (rp = res; rp != NULL; rp = rp->ai_next) {
        sock_fd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sock_fd < 0) continue;

        if (connect(sock_fd, rp->ai_addr, rp->ai_addrlen) == 0) break;

        close(sock_fd);
        sock_fd = -1;
    }
    freeaddrinfo(res);

    if (sock_fd < 0) perror("connect");
    return sock_fd;
}

static void relay_loop(int sock_fd) {
    struct pollfd pfds[2];
    char buf[BUF_SIZE];

    pfds[0].fd = STDIN_FILENO;
    pfds[0].events = POLLIN;
    pfds[1].fd = sock_fd;
    pfds[1].events = POLLIN;

    while (1) {
        if (poll(pfds, 2, -1) < 0) {
            if (errno == EINTR) continue;
            perror("poll");
            break;
        }

        // Data from stdin -> send to socket
        if (pfds[0].revents & (POLLIN | POLLHUP)) {
            ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));
            if (n <= 0) {
                // Close write-half on EOF so remote peer knows we're done sending
                shutdown(sock_fd, SHUT_WR);
                pfds[0].fd = -1; // Stop polling stdin
            } else {
                ssize_t sent = 0;
                while (sent < n) {
                    ssize_t w = write(sock_fd, buf + sent, n - sent);
                    if (w <= 0) return;
                    sent += w;
                }
            }
        }

        // Data from socket -> write to stdout
        if (pfds[1].revents & (POLLIN | POLLHUP | POLLERR)) {
            ssize_t n = read(sock_fd, buf, sizeof(buf));
            if (n <= 0) break; // Remote closed connection
            ssize_t written = 0;
            while (written < n) {
                ssize_t w = write(STDOUT_FILENO, buf + written, n - written);
                if (w <= 0) return;
                written += w;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    int sock_fd = -1;

    if (argc == 3 && strcmp(argv[1], "-l") == 0) {
        sock_fd = start_server(argv[2]);
    } else if (argc == 3) {
        sock_fd = start_client(argv[1], argv[2]);
    } else {
        fprintf(stderr, "Usage: %s [-l] <host/port> <port>\n", argv[0]);
        return 1;
    }

    if (sock_fd < 0) return 1;

    relay_loop(sock_fd);
    close(sock_fd);
    return 0;
}
    */

    int main(){return 0;}