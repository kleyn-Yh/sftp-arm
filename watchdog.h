#ifndef WATCHDOG_H
#define WATCHDOG_H

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <QString>
#include <linux/watchdog.h>


#define WDOG_DEV "/dev/watchdog"


class WatchDog
{
public:
    WatchDog();

    void watchdog_timeout(int timeout);/* 设置超时时间 */

    void watchdog_start();

    void watchdog_feed();/* 喂狗*/

private:
    void watchdog_init();

private:
    struct watchdog_info info;
    int fd;
    int op;

};

#endif // WATCHDOG_H
