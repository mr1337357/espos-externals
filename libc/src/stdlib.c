#include <stdlib.h>
#include <string.h>
#include "espos/lib.h"

int atoi(const char *nptr)
{
   int neg = 1;
   int output = 0;
   if(*nptr == '-')
   {
      nptr++;
      neg = -1;
   }
   while(*nptr >= '0' && *nptr <= '9')
   {
      output *= 10;
      output += *nptr-'0';
      nptr++;
   }
   return output * neg;
}

void *malloc(size_t size)
{
   void *retp;
   struct {void **retp; int size;} malloccall = {.retp = &retp, .size = size};
   do_syscall(SYSCALL_MALLOC, &malloccall);
   return retp;
}

void *realloc(void *p, size_t size)
{
   void *newbuff = 0;
   if(size != 0)
   {
      newbuff = malloc(size);
   }
   if(newbuff && p)
   {
      memcpy(newbuff,p,size);
   }
   return newbuff;
}

void *calloc(size_t n, size_t size)
{
   int malloc_size = n * size;
   void *buffer = malloc(malloc_size);
   return memset(buffer, 0, malloc_size);
}

void free(void *ptr)
{
   do_syscall(SYSCALL_FREE,ptr);
}