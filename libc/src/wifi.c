#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <string.h>

#include "espos/wifi.h"

int wifi_open()
{
    return open("/dev/wifi",O_RDWR);
}

int wifi_start_scan(int fd)
{
    return ioctl(fd, WIFI_IOCTL_INIT_SCAN);
}

int wifi_scan_next(int fd, struct ap_info_v1 *ap_info)
{
    ap_info->ap_info_version = 1;
    return ioctl(fd, WIFI_IOCTL_SCAN_NEXT,ap_info);
}

int wifi_connect(int fd, char *ssid, char *password)
{
    struct sta_data sta;
    sta.ssid = ssid;
    sta.pass = password;
    sta.bssid = 0;
    return ioctl(fd, WIFI_IOCTL_INIT_STA, &sta);
}

int wifi_get_ip(int fd, uint32_t *ip)
{
    return ioctl(fd, WIFI_IOCTL_GET_IP, ip);
}

int wifi_stop(int fd)
{
    return ioctl(fd, WIFI_IOCTL_DEINIT);
}

int wifi_close(int fd)
{
    close(fd);
}