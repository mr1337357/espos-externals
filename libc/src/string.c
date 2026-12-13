#include <string.h>

size_t strlen(const char *msg)
{
   size_t len;
   for(len=0;*msg++;len++);
   return len;
}

void *mempcpy(void *restrict dest, const void *restrict src, size_t n)
{
   int i;
   unsigned char *dstp = dest;
   const unsigned char *srcp = src;
   for(i=0;i<n;i++)
   {
      *dstp++ = srcp[i];
   }
   return dstp;
}

void *memcpy(void *restrict dest, const void *restrict src, size_t len)
{
   int i;
   unsigned char *dstp = dest;
   const unsigned char *srcp = src;
   for(i=0;i<len;i++)
   {
      dstp[i] = srcp[i];
   }
   return dest;
}

void *memset(void *a, int c, size_t n)
{
   int i;
   unsigned char *pa = (unsigned char *)a;
   for(i=0;i<n;i++)
   {
      pa[i] = c;
   }
   return a;
}

void *memmove(void *dest, const void *src, size_t n)
{
   int i;
   unsigned char *dp;
   unsigned char *sp;
   if(sp > dp)
   {
      for(i=0;i<n;i++)
      {
         dp[i] = sp[i];
      }
   }
   else
   {
      for(i=n-1;i>=0;i--)
      {
         dp[i] = sp[i];
      }
   }
   return dest;
}

int memcmp(const void *s1, const void *s2, size_t n)
{
   int i;
   const unsigned char *s1p = s1;
   const unsigned char *s2p = s2;
   for(i=0;i<n;i++)
   {
      if(s1p[i] < s2p[i])
      {
         return -1;
      }
      if(s1p[i] > s2p[i])
      {
         return 1;
      }
   }
   return 0;
}

char *stpcpy(char *restrict dst, const char *restrict src)
{
   char *dstp = dst;
   const char *srcp = src;
   while(*srcp != 0)
   {
      *dstp++ = *srcp++;
   }
   *dstp = 0;
   return dstp;
}

char *strcpy(char *restrict dst, const char *restrict src)
{
   char *dstp = dst;
   const char *srcp = src;
   while(*srcp != 0)
   {
      *dstp++ = *srcp++;
   }
   *dstp = 0;
   return dst;
}

char *strcat(char *restrict dst, const char *restrict src)
{
   stpcpy(dst + strlen(dst), src);
   return dst;
}

int strncmp(const char *a, const char *b, size_t n)
{
   int i;
   for(i=0;i<n;i++)
   {
      if(a[i] == 0 || a[i] != b[i])
      {
         return a[i] - b[i];
      }
   }
   return 0;
}

int strcmp(const char *a, const char *b)
{
   return strncmp(a,b,strlen(a)+1);
}

char *strchr(const char *s, int c)
{
   int i;
   for(i=0;s[i];i++)
   {
      if(s[i] == c)
      {
         return (char *)&s[i];
      }
   }
   return 0;
}

char *strtok(char *input, const char *delim)
{
   static char *mem;
   char *temp;
   if(input)
   {
      mem = input;
   }
   if(mem == 0)
   {
      return 0;
   }
   temp = mem;
   while(strchr(delim,*temp))
   {
      temp++;
   }
   if(*temp == 0)
   {
      return 0;
   }
   mem = temp;
   while(!strchr(delim,*mem))
   {
      if(*mem == 0)
      {
         mem = 0;
         return temp;
      }
      mem++;
   }
   *mem = 0;
   mem++;
   return temp;
}