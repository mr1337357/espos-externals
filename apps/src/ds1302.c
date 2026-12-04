#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdint.h>


#include "espos/gpio.h"

//DS1302 Register Addresses
#define DS1302_REG_TIMEDATE         0x80
#define DS1302_REG_TIMEDATE_BURST   0xBE
#define DS1302_REG_TCR              0x90
#define DS1302_REG_RAM_BURST        0xFE
#define DS1302_REG_RAMSTART         0xC0
#define DS1302_REG_RAMEND           0xFD
#define READ_FLAG                   0x01

int CLOCKPIN = 0;
int DATPIN = 0;
int ENPIN = 0;

int clkfd;
int datfd;
int rstfd;

int gpio_from_env(char *env)
{
    int index;
    char *name = getenv(env);
    if(!name)
    {
        return -1;
    }
    index = atoi(name);
    if(index < 0)
    {
        return -1;
    }
    return gpio_open(index);
}

int open_gpios()
{

    clkfd = gpio_from_env("PIN_CLK");
    datfd = gpio_from_env("PIN_DAT");
    rstfd = gpio_from_env("PIN_RST");
    if(clkfd < 0 || datfd < 0 || rstfd < 0)
    {
        return -1;
    }
    gpio_set_mode(clkfd,GPIO_MODE_OUTPUT);
    gpio_set_mode(datfd,GPIO_MODE_INPUT);
    gpio_set_mode(rstfd,GPIO_MODE_OUTPUT);
    gpio_setOutput(rstfd,0);
    return 0;
}

void start_transaction()
{
    gpio_setOutput(clkfd,0);
    gpio_setOutput(rstfd,1);
    usleep(4);
}

void end_transaction()
{
    gpio_setOutput(rstfd,0);
    usleep(4);
}

void write_byte(uint8_t byte)
{
    int i;
    gpio_set_mode(datfd,GPIO_MODE_OUTPUT);
    usleep(1);
    for(i=0;i<8;i++)
    {
        gpio_setOutput(datfd,byte&1);
        usleep(1);
        gpio_setOutput(clkfd,1);
        usleep(1);
        if(i==7)
        {
            gpio_set_mode(datfd, GPIO_MODE_INPUT);
        }
        gpio_setOutput(clkfd,0);
        byte>>=1;
    }
}

uint8_t read_byte()
{
    int i;
    uint8_t byte;
    gpio_set_mode(datfd,GPIO_MODE_INPUT);
    for(i=0;i<8;i++)
    {
        byte >>= 1;
        byte |= gpio_getInput(datfd)?0x80:0x00;
        gpio_setOutput(clkfd,1);
        usleep(1);
        gpio_setOutput(clkfd,0);
        usleep(1);
    }
    return byte;
}

uint8_t bcd2int(uint8_t bcd)
{
    return bcd;
    uint8_t out = 10 * (bcd>>4) | (bcd&0x0F);
    return out;
}

uint8_t int2bcd(uint8_t num)
{
    uint8_t out = 0;
    if(num > 99)
    {
        num = 99;
    }
    out = ((num/10)<<4) | (num%10);
    return out;
}

void GetDateTime()
{
    start_transaction();
    write_byte(DS1302_REG_TIMEDATE_BURST | READ_FLAG);

    uint8_t second = bcd2int(read_byte() & 0x7F);
    uint8_t minute = bcd2int(read_byte());
    uint8_t hour = bcd2int(read_byte());
    uint8_t dayOfMonth = bcd2int(read_byte());
    uint8_t month = bcd2int(read_byte());

    read_byte();  // throwing away day of week as we calculate it

    uint16_t year = bcd2int(read_byte()) + 2000;

    read_byte();  // throwing away write protect flag

    end_transaction();
    printf("%d.%d.%d %d:%d:%d\n",year,month,dayOfMonth,hour,minute,second);
    return;
}

int main(int argc, char **argv)
{
    if(open_gpios() < 0)
    {
        fprintf(stderr,"failed to open GPIOs\n");
        return 1;
    }
    GetDateTime();
    return 0;
}
