#include "frmmain.h"

frmmain::frmmain(QWidget *parent)
    : QWidget(parent)
{
    qInfo() << "开始运行...";
    qInfo() << "软件版本号： V1.1.7" << endl;

    /* 初始化sql */
    //mySqlDatebase_Init();
    /* http服务器实例化 */
    httpServer = new HttpServer;
    connect(httpServer, SIGNAL(sendfileTosftp(QString)), &sftpClient, SLOT(Sendfile_sftp(QString)));
    connect(this, SIGNAL(sendSurplusFile()), &sftpClient, SLOT(SendfileSurplus_sftp()));

    /* 打开看门狗 */
    watchDog.watchdog_timeout(30);
    watchDog.watchdog_start();

    Main_ControlTimer = new QTimer(this);
    connect(Main_ControlTimer, SIGNAL(timeout()), this, SLOT(Main_ControlEvent()));
    Main_ControlTimer->start(1000);         //开启1000ms定时器
    

    sftpClient.start();
    connect(&sftpClient, SIGNAL(FeedDog_sig()), this, SLOT(FeedDog_slot()));
}

frmmain::~frmmain()
{
    delete Main_ControlTimer;
}

/*
 * @功	能	日志清理函数
 * @参	数	文件路径，天数
 * */
void frmmain::cleanOldFiles(const QString &directoryPath, int maxDays)
{
    // 创建 QDir 对象
    QDir dir(directoryPath);

    // 检查目录是否有效
    if (!dir.exists()) {
        qWarning() << "Directory does not exist:" << directoryPath;
        return;
    }

    // 获取目录下的所有文件和子目录
    QFileInfoList fileList = dir.entryInfoList(QDir::Files | QDir::NoDotAndDotDot, QDir::Time);

    // 获取当前时间
    QDateTime currentDateTime = QDateTime::currentDateTime();

    // 遍历文件列表
    foreach (const QFileInfo &fileInfo, fileList) {
        // 获取文件的最后修改时间
        QDateTime lastModified = fileInfo.lastModified();

        // 计算文件的存活天数
        int daysOld = lastModified.daysTo(currentDateTime);

        // 如果文件超过 maxDays（默认 30 天），则删除该文件
        if (daysOld > maxDays) {
            qWarning() << "Deleting file:" << fileInfo.filePath() << ", Age:" << daysOld << "days";

            // 删除文件
            if (QFile::remove(fileInfo.filePath())) {
                qInfo() << "File deleted successfully.";
            } else {
                qWarning() << "Failed to delete file.";
            }
        }
    }
}

// 检查磁盘使用情况
bool frmmain::checkDiskUsage(float threshold)
{
    // 获取根目录的磁盘信息
    QStorageInfo storage = QStorageInfo::root();
    if (!storage.isValid()) {
        qWarning() << "Invalid storage!";
        return false;
    }
    storage.refresh(); // 刷新存储信息
    // 获取磁盘空间使用情况
    quint64 totalSpace = storage.bytesTotal();
    quint64 freeSpace = storage.bytesFree();
    quint64 usedSpace = totalSpace - freeSpace;  // 计算已用空间
    float usagePercentage = (float)usedSpace / totalSpace;
    qDebug() << "totalSpace:" << totalSpace;
    qDebug() << "freeSpace:" << freeSpace;
    qInfo() << "Disk usage:" << usagePercentage * 100 << "%";

    // 如果使用量超过阈值，返回 true
    return usagePercentage >= threshold;
}
// 删除指定目录中最久生成的 N 个文件
void frmmain::deleteOldestFile(const QString &directoryPath, int count)
{
    QDir dir(directoryPath);
    if (!dir.exists()) {
        qWarning() << "Directory does not exist!";
        return;
    }

    QFileInfoList files = dir.entryInfoList(QDir::Files, QDir::Time);

    if (files.isEmpty()) {
        qWarning() << "No files to delete!";
        return;
    }

    // 删除最久生成的 N 个文件
    int deletedCount = 0;
    for (const QFileInfo &file : files) {
        if (deletedCount >= count) {
            break;  // 删除指定数量的文件
        }

        qDebug() << "Deleting file:" << file.absoluteFilePath();

        if (QFile::remove(file.absoluteFilePath())) {
            qDebug() << "File deleted successfully:" << file.absoluteFilePath();
            deletedCount++;
        } else {
            qWarning() << "Failed to delete file:" << file.absoluteFilePath();
        }
    }

    if (deletedCount == 0) {
        qWarning() << "No files were deleted.";
    } else {
        qDebug() << "Total" << deletedCount << "files deleted.";
    }
}

void frmmain::FeedDog_slot()
{
    watchDog.watchdog_feed();/* 喂狗 */
}
/*
 * @功	能	清理内存
 * @参	数	无
 * */
bool frmmain::get_mem_usage__()
{
    QProcess process;
    float free_rom = 0;
    process.start("free -m"); //使用free完成获取
    process.waitForFinished();
    process.readLine();
    QString str=process.readLine();
    str.replace("\n","");
    str.replace(QRegExp("( ){1,}")," ");//将连续空格替换为单个空格 用于分割
    auto lst = str.split(" ");if(lst.size() > 6)
    {
        qWarning("mem total:%.0lfMB free:%.0lfMB",lst[1].toDouble(),lst[3].toDouble());
        free_rom = lst[3].toDouble();
        if(free_rom < 100)
        {
            QProcess::execute(QString("sync"));//同步数据
            QProcess::execute(QString("sync"));//同步数据
            QProcess::execute(QString("sync"));//同步数据
            QProcess::execute( "/bin/sh -c \"echo 1 > /proc/sys/vm/drop_caches\"" );
            qWarning() << "内存过低，释放内存！";
        }

        return true;
    }
    return false;
}
/*
 * @功	能	主事件处理定时器
 * @参	数	无
 * */
void frmmain::Main_ControlEvent()
{
    // 指定需要清理的目录路径
    QString directoryPath_file = "/home/baolong/send_file";
    QString directoryPath_log = "/home/baolong/log_run";
    static int check_count = 0;
    static int intervalS = 550;
    static int heartTimes = 0;
    // 获取当前时间
    QTime currentTime = QTime::currentTime();
    // 判断是否是12点整
    if (currentTime.hour() == 0x03 && currentTime.minute() == 0x00 && currentTime.second() == 0x00)
    {
        // 设备重启的命令（Linux）
        QProcess::execute("sudo reboot");
    }
    if(intervalS >=600)//10分钟查询一次
    {
        intervalS = 0;
        cleanOldFiles(directoryPath_file, 30);// 清理 30 天前的文件
        cleanOldFiles(directoryPath_log, 30);// 清理 30 天前的日志
    }
    if(heartTimes >= 10)//10s一次心跳
    {
        if (checkDiskUsage(0.85)) {
            // 如果使用率超过 80%，删除指定目录下最久生成的 100 个文件
            QString directoryPath = "/home/baolong/send_file";  // 替换为你的目录路径
            deleteOldestFile(directoryPath, 100);
        }
        if(AppConfig::NetworkError == false)
        {
            emit sendSurplusFile();
        }
        qInfo() << "heart running...";
        heartTimes = 0;
    }
    if(check_count > 60*10)
    {
        check_count = 0;
        if(!get_mem_usage__())
        {
            qWarning() << "内存查询失败";
        }
    }
    check_count++;
    intervalS++;
    heartTimes++;
    FeedDog_slot();
}
