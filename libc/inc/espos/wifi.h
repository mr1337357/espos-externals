#include <stdint.h>

#define _IOCTL(x,y) (long)((x<<8)|(y<<0))

#define WIFI_IOCTL 'w'

#define WIFI_IOCTL_INIT_SCAN _IOCTL(WIFI_IOCTL,1)
#define WIFI_IOCTL_SCAN_NEXT _IOCTL(WIFI_IOCTL,2)
#define WIFI_IOCTL_INIT_STA  _IOCTL(WIFI_IOCTL,3)
#define WIFI_IOCTL_GET_IP    _IOCTL(WIFI_IOCTL,4)
#define WIFI_IOCTL_DEINIT    _IOCTL(WIFI_IOCTL,5)

typedef enum {
    WIFI_MODE_NULL = 0,  /**< Null mode */
    WIFI_MODE_STA,       /**< Wi-Fi station mode */
    WIFI_MODE_AP,        /**< Wi-Fi soft-AP mode */
    WIFI_MODE_APSTA,     /**< Wi-Fi station + soft-AP mode */
    WIFI_MODE_NAN,       /**< Wi-Fi NAN mode */
    WIFI_MODE_MAX
} wifi_mode_t;

struct sta_data
{
    char *ssid;
    char *pass;
    uint8_t *bssid;
};

struct ap_info_v1
{
    uint8_t ap_info_version;
    char ssid[32];
    uint8_t bssid[6];

};

int wifi_open();

int wifi_start_scan(int fd);

int wifi_scan_next(int fd, struct ap_info_v1 *ap_info);

int wifi_connect(int fd, char *ssid, char *password);

int wifi_get_ip(int fd, uint32_t *ip);

int wifi_stop(int fd);

int wifi_close(int fd);