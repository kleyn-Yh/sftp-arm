#ifndef FRMMAIN_H
#define FRMMAIN_H

#include <QWidget>
/* ===***===***===***===***http网络通信***===***===***===***=== */
#include "httpserver.h"

#include <QCoreApplication>
#include <QFile>

#include <QTimer>
#include <QTime>
#include <QMetaObject>


#include "appconfig.h"
#include "sftpclient.h"
#include "watchdog.h"

//=============================================================//
#include <QStorageInfo>
#include <QFileInfo>
#include <QDir>

class frmmain : public QWidget
{
    Q_OBJECT

public:
    frmmain(QWidget *parent = nullptr);

    ~frmmain();

private:
    QTimer *Main_ControlTimer;      /* 事件定时器100ms */

    WatchDog watchDog;           /* 看门狗 */
    /* ===***===***===***===***网络通信***===***===***===***=== */
    HttpServer *httpServer;

    SFTPClient sftpClient;      /* 创建sftp客户端 */

private:
    void cleanOldFiles(const QString &directoryPath, int maxDays);

    bool get_mem_usage__();

    bool checkDiskUsage(float threshold);

    void deleteOldestFile(const QString &directoryPath, int count);

private slots:
    void Main_ControlEvent();       /* 事件处理定时器，led */

    void FeedDog_slot();

signals:
    void sendSurplusFile();

};
#endif // FRMMAIN_H
