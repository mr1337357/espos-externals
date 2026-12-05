#include <unistd.h>

#include "espos/lib.h"

int chdir(const char *path)
{
   return do_syscall(SYSCALL_CHDIR, (void *)path);
}

char *getcwd(char *path, size_t len)
{
   struct {char *path; int len;} getcwdcall = {.path = path, .len = len};
   do_syscall(SYSCALL_GETCWD, &getcwdcall);
   return path;
}

int dup2(int oldfd, int newfd)
{
   struct {int oldfd; int newfd;} dup2call = {.oldfd = oldfd, .newfd = newfd};
   return do_syscall(SYSCALL_DUP2, &dup2call);
}

int optind = 1;
int opterr;
int optopt;
int optreset;

char *optarg;

int getopt(int argc, char * const argv[], const char *optstring)
{
   int i;
   if(optind == argc || argv[optind][0] != '-')
   {
      return -1;
   }
   for(i=0;optstring[i];i++)
   {
      if(argv[optind][1] == optstring[i])
      {
         optopt = argv[optind][1];
         if(optstring[i+1] == ':')
         {
            optind++;
            optarg = argv[optind];
         }
         optind++;
         return optopt;
      }
   }
   optopt = argv[optind][1];
   return '?';
}
