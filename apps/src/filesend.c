#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    int arg;
    while((arg = getopt(argc,argv,"rs")) > 0)
    {
    }
    return 0;
}
