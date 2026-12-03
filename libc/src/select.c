#include <sys/select.h>
#include <poll.h>

#include "espos/lib.h"

typedef struct
{
    int nfds;
    fd_set *readfds;
    fd_set *writefds;
    fd_set *exceptfds;
    struct timeval *timeout;
} select_args;

int select(int nfds, fd_set *readfds, fd_set *writefds, fd_set *errfds, struct timeval *timeout)
{
    select_args sa = {nfds, readfds, writefds, errfds, timeout};
    return do_syscall(SYSCALL_SELECT,&sa);
}

int poll(struct pollfd *fds, nfds_t nfds, int timeout)
{
    int rv;
    int i;
    int select_nfds = 0;
    fd_set readfds;
    fd_set writefds;
    fd_set exceptfds;
    struct timeval tv;
    select_args sa = { select_nfds, &readfds, &writefds, &exceptfds, &tv};
    FD_ZERO(&readfds);
    FD_ZERO(&writefds);
    FD_ZERO(&exceptfds);
    for(i=0;i<nfds;i++)
    {
        fds[i].revents = 0;
        if(fds[i].events & (POLLIN|POLLPRI))
        {
            FD_SET(fds[i].fd, &readfds);
        }
        if(fds[i].events & POLLOUT)
        {
            FD_SET(fds[i].fd, &writefds);
        }
        FD_SET(fds[i].fd, &exceptfds);
        if(fds[i].fd > select_nfds)
        { 
            select_nfds = fds[i].fd;
        }
    }
    sa.nfds = select_nfds + 1;
    if(timeout)
    {
        tv.tv_sec = timeout / 1000;
        tv.tv_usec = (timeout % 1000) * 1000;        
    }
    else
    {
        sa.timeout = 0;
    }
    rv = do_syscall(SYSCALL_SELECT,&sa);
    if(rv < 0)
    {
        return -1;
    }
    rv = 0;
    for(i=0;i<nfds;i++)
    {
        if(FD_ISSET(fds[i].fd, &readfds))
        {
            fds[i].revents |= POLLIN;
        }
        if(FD_ISSET(fds[i].fd, &writefds))
        {
            fds[i].revents |= POLLOUT;
        }
        if(FD_ISSET(fds[i].fd, &exceptfds))
        {
            if(fds[i].events & POLLPRI)
            {
                fds[i].revents |= POLLPRI;
            }
            else
            {
                fds[i].revents |= POLLERR;
            }
        }
        if(fds[i].revents)
        {
            rv++;
        }
    }
    return rv;
}