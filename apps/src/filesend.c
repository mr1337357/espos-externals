#include <stdio.h>
#include <string.h>
#include <unistd.h>

void print_help()
{
   printf("invoke with -r to receive a file\n");
   printf("invoke with -s to send a file\n");
   return;
}

void receivefile()
{
}

void sendfile(char *filename)
{
   printf("send file %s\n",filename);
}

int main(int argc, char **argv)
{
   int mode = 0;
   int arg;
   while((arg = getopt(argc,argv,"rsh")) > 0)
   {
      switch(arg)
      {
         case 'r':
            if(mode)
            {
               print_help();
               return 1;
            }
            mode = arg;
            break;
         case 's':
            if(mode)
            {
               print_help();
               return 1;
            }
            mode = arg;
            break;
         case 'h':
            print_help();
            return 1;
            break;
         default:
            print_help();
            return 1;
            break;
      }
   }
   if(mode == 0)
   {
      print_help();
      return 1;
   }
   switch(mode)
   {
      case 'r':
         receivefile();
         break;
      case 'w':
         sendfile(argv[optind]);
         break;
   }
   return 0;
}
