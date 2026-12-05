#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define FILESEND_VERSION "0.1"

FILE *terminal = 0;

void print_help()
{
   printf("filesend sends and receives files over terminal\n");
   printf("options:\n");
   printf("  -r to receive a file\n");
   printf("  -s to send a file\n");
   printf("  -t to select a serial terminal. This also will assume the other end is a shell and invoke filesend\n");
   return;
}

char *hextable="0123456789ABCDEF";

//note: expects hex to be double length in size
void hexencode(char *hex, uint8_t *data, int length)
{
   int i;
   for(i=0;i<length;i++)
   {
      hex[2*i] = hextable[data[i]>>4];
      hex[2*i+1] = hextable[data[i]&0x0F];
   }
}

uint8_t unhex[256];

void init_hexdecode()
{
   int i;
   for(i=0;i<256;i++)
   {
      unhex[i] = 0xFF;
   }
   for(i=0;i<16;i++)
   {
      unhex[ hextable[i]]=i;
   }
}

//note: length is data length, not hex length
int hexdecode(uint8_t *data, char *hex, int length)
{
   int i;
   uint16_t outbyte;
   for(i=0;i<length;i++)
   {
      outbyte = unhex[hex[2*i]];
      if(outbyte > 0x000F)
      {
         return i;
      }
      outbyte <<= 4;
      outbyte |= unhex[hex[2*i+1]];
      if(outbyte > 0x00FF)
      {
         return i;
      }
      data[i] = outbyte;
   }
   return i;
}

void receivefile(char *filename)
{
   FILE *outfile;
   int readlen;
   int small_readlen;
   char hexbuffer[256];
   char databuffer[128];
   fprintf(stderr, "receive file %s\n",filename);
   outfile = fopen(filename,"w");
   if(!outfile)
   {
      fprintf(stderr,"couldn't open %s\n",filename);
      return;
   }
   if(terminal)
   {
      fprintf(terminal, "filesend -v " FILESEND_VERSION " -s %s\n",filename);
   }
   else
   {
      terminal=stdin;
   }
   while(1)
   {
      readlen = 0;
      for(small_readlen=1;small_readlen || readlen == 256;)
      {
         small_readlen = fread(hexbuffer+readlen,1,256-readlen,terminal);
         if(small_readlen < 1)
         {
            break;
         }
         readlen += small_readlen;
         fprintf(stderr,"readlen %d\n",readlen);
      }
      fprintf(stderr,"bytes %x %x %x %x\n", hexbuffer[0], hexbuffer[1], hexbuffer[2], hexbuffer[3]);
      readlen = hexdecode(databuffer, hexbuffer, readlen/2);
      fprintf(stderr, "wrote %d bytes\n",readlen);
      fwrite(databuffer,1,readlen,outfile);
      if(readlen < 128)
      {
         break;
      }
   }
   fclose(outfile);
}

void sendfile(char *filename)
{
   FILE *infile;
   int readlen;
   char hexbuffer[256];
   char databuffer[128];   
   fprintf(stderr, "send file %s\n",filename);
   infile = fopen(filename,"r");
   if(!infile)
   {
      fprintf(stderr,"couldn't open %s\n",filename);
      return;
   }
   if(terminal)
   {
      fprintf(terminal, "filesend -v " FILESEND_VERSION " -r %s\n",filename);
   }
   else
   {
      terminal= stdout;
   }
   while(1)
   {
      readlen = fread(databuffer,1,128,infile);
      hexencode(hexbuffer,databuffer,readlen);
      fwrite(hexbuffer,1,readlen*2,terminal);
      if(readlen < 128)
      {
         break;
      }
   }
   fprintf(terminal,"\n\n");
}

int main(int argc, char **argv)
{
   int mode = 0;
   int arg;
   char *terminalname = 0;
   char *version = 0;
   init_hexdecode();
   while((arg = getopt(argc,argv,"rst:v:h")) > 0)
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
         case 'v':
            version = optarg;
            if(!strcmp(version,FILESEND_VERSION))
            {
               fprintf(stderr,"version mismatch\n");
               return 1;
            }
            break;
         case 'h':
            print_help();
            return 1;
            break;
         case 't':
            terminalname = optarg;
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
   if(terminalname)
   {
      terminal = fopen(terminalname,"r+");
      if(terminal == 0)
      {
         printf("could not open terminal %s\n",terminal);
         return 1;
      }
   }
   switch(mode)
   {
      case 'r':
         receivefile(argv[optind]);
         break;
      case 's':
         sendfile(argv[optind]);
         break;
   }
   return 0;
}
