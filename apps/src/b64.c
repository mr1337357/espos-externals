#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

char *b64 = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

void b64_encode(uint8_t *output, uint8_t *input, int length)
{
    int i;
    int o;
    uint32_t input_value;
    int skip = 0;
    i = 0;
    o = 0;
    while(i<length)
    {
        input_value = input[i++];
        input_value <<= 8;
        if(i < length)
        {
            input_value |= input[i++];
        }
        else
        {
            skip++;
        }
        input_value <<= 8;
        if(i < length)
        {
            input_value |= input[i++];
        }
        else
        {
            skip++;
        }
        output[o++]=b64[(input_value>>18)&0x3F];
        output[o++]=b64[(input_value>>12)&0x3F];
        if(skip < 2)
        {
            output[o++]=b64[(input_value>> 6)&0x3F];
        }
        else
        {
            output[o++]='=';
        }
        if(skip < 1)
        {
            output[o++]=b64[(input_value>> 0)&0x3F];
        }
        else
        {
            output[o++]='=';
        }
    }

}

void b64_decode(uint8_t *output, uint8_t *input, int length)
{

}


int main(int argc, char **argv)
{
    int infd;
    int outfd;
    int decblocksize = 255;
    int enblocksize = ((decblocksize+2)/3)*4;
    int readlen;
    uint8_t *encoded;
    uint8_t *decoded;
    if(argc < 2 || argc > 4)
    {
        goto __USAGE;
    }
    if(argv[1][0] != '-')
    {
        goto __USAGE;
    }
    infd = open(argv[2],O_RDONLY);
    outfd = 1;
    if(argc > 3)
    {
        outfd = open(argv[3],O_WRONLY|O_CREAT,0666);
    }
    if(infd < 0 || outfd < 0)
    {
        printf("could not open file\n");
    }
    encoded = malloc(enblocksize);
    decoded = malloc(decblocksize); 
    while(1)
    {
        readlen = read(infd,decoded,decblocksize);
        if(readlen < 1)
        {
            break;
        }
        b64_encode(encoded,decoded,readlen);
        write(outfd,encoded,(readlen+2)/3*4);
    }
    return 0;
__USAGE:
    fprintf(stderr,"usage: %s -d/-e [infile] [outfile]\n", argv[0]);
    return 1;
}
