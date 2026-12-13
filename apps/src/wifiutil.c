#include <stdio.h>
#include <getopt.h>
#include <string.h>

#include <espos/wifi.h>

const char *wifi_modes[] =
{
    [WIFI_MODE_NULL] = "off",
    [WIFI_MODE_STA] = "connected",
    [WIFI_MODE_AP] = "router",
    [WIFI_MODE_APSTA] = "bridge",
    [WIFI_MODE_NAN] = "nan",
};

void wifi_list(int wifi)
{
    struct ap_info_v1 ap_info;
    wifi_start_scan(wifi);
    while(wifi_scan_next(wifi, &ap_info) > 0)
    {
        printf("SSID: %s\n",ap_info.ssid);
    }
    wifi_stop(wifi);
}

int main(int argc, char **argv)
{
    uint32_t ip;
    int wifi;
    int rv;
    if(argc < 2)
    {
        fprintf(stderr,"usage: %s scan\n",argv[0]);
        fprintf(stderr,"usage: %s connect \"ssid\" \"password\"\n", argv[0]);
        fprintf(stderr,"usage: %s status\n",argv[0]);
        fprintf(stderr,"usage: %s stop\n",argv[0]);
        return 1;
    }
    wifi = wifi_open();
    if(wifi<0)
    {
        fprintf(stderr,"failed to open wifi\n");
        return 1;
    }
    if(!strcmp(argv[1],"scan"))
    {
        wifi_list(wifi);
    }
    if(!strcmp(argv[1],"connect"))
    {
        if(argc < 3)
        {
            fprintf(stderr, "missing network name\n");
            return 1;
        }
        rv = wifi_connect(wifi,argv[2],(argc >= 4)?argv[3]:0);
        if(rv < 0)
        {
            fprintf(stderr,"failed to connect\n");
            return 1;
        }
    }
    if(!strcmp(argv[1],"status"))
    {
        rv = wifi_get_ip(wifi, &ip);
        if(rv >= 0)
        {
            printf("wifi mode %s\n",wifi_modes[rv]);
            printf("ip: %d.%d.%d.%d\n",ip>>24,(ip>>16)&0xFF,(ip>>8)&0xFF,(ip>>0)&0xFF);
        }
    }
    if(!strcmp(argv[1],"stop"))
    {
        wifi_stop(wifi);
    }
    wifi_close(wifi);
    return 0;
}