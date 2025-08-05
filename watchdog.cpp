#include "watchdog.h"
#include <QDebug>

WatchDog::WatchDog()
{
    watchdog_init();
}

void WatchDog::watchdog_init()
{
    /* 打开看门狗 */
    fd = open(WDOG_DEV, O_RDWR);
    if (0 > fd)
    {
        qDebug("open error: %s: %s\n", WDOG_DEV, strerror(errno));
        exit(EXIT_FAILURE);
    }

     /* 打开之后看门狗计时器会开启、先停止它 */
    op = WDIOS_DISABLECARD;
    if (0 > ioctl(fd, WDIOC_SETOPTIONS, &op))
    {
        qDebug("ioctl error: WDIOC_SETOPTIONS: %s\n", strerror(errno));
        close(fd);
        exit(EXIT_FAILURE);
    }
}

void WatchDog::watchdog_timeout(int timeout)
{
    if (0 > ioctl(fd, WDIOC_SETTIMEOUT, &timeout)) {
        qDebug("ioctl error: WDIOC_SETTIMEOUT: %s\n", strerror(errno));
        close(fd);
        exit(EXIT_FAILURE);
    }
}
/* 设置超时时间 */
void WatchDog::watchdog_start()
{
    /* 开启看门狗计时器 */
    op = WDIOS_ENABLECARD;
    if (0 > ioctl(fd, WDIOC_SETOPTIONS, &op))
    {
        qDebug("ioctl error: WDIOC_SETOPTIONS: %s\n", strerror(errno));
        close(fd);
        exit(EXIT_FAILURE);
    }
}
/* 喂狗*/
void WatchDog::watchdog_feed()
{
    ioctl(fd, WDIOC_KEEPALIVE, NULL);
}
