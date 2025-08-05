#ifndef APPCONFIG_H
#define APPCONFIG_H

#include "QString"

#include <QSqlDatabase>     //可以用来连接和打开数据库
#include <QSqlQuery>        //可以用来真正访问操作数据库
#include <QSqlError>
#include <QDateTime>
#include <QLocale>

#include <QDir>

//设备心跳参数
typedef struct
{
    bool is_notify_heartbeat;        //回传开关（0-不回传；1-回传信息）
    int notify_interval;            //回传间隔
    QString notify_url;             //回传地址
} DEV_HEART;

//补传文件
typedef struct
{
    int real_id;
    QString filePath;  //没有发送的文件名路径
    QString sftp_filePath;

    int cur_logs_sumnum;            //日志总数量
    int cur_logs_number;            //当前日志编号

} PASS_BACK_PARM;

class AppConfig
{
public:
    //搜索配置
    static QString SearchDeviceADDR;  //指定设备地址

    static int SearchInterval;      //搜索间隔(单位毫秒)

    static int SearchTimeout;       //超时时间(单位毫秒)

    static bool SearchClear;        //自动清空(每次都重新搜索)

    static bool NetworkError;       //网络异常标志

    static bool TcpconnectError;    //TCP连接

//    static bool FileSendflag;     //文件发送失败

    static PASS_BACK_PARM FileInfo;
};

union CHAR_FLOAT_UN{
    char chData[4];
    float floatData;
};

extern QSqlDatabase parmdb;
extern QSqlDatabase logdb;

void mySqlDatebase_Init(void);

void insertLog_Sql(QString filePath, QString sftp_filePath);//插入日志

bool deleteLog_Sql(int id);         //从数据库删除日志

bool clearDir(QString path);        //删除文件夹和文件

void Float2str(char* at, float tmp);//float转str

#endif // APPCONFIG_H
