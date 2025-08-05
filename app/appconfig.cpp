#include "appconfig.h"

#include <QDebug>

QSqlDatabase parmdb;
QSqlDatabase logdb;

QString AppConfig::SearchDeviceADDR = "";  //指定设备地址

int AppConfig::SearchInterval = 1000;

int AppConfig::SearchTimeout = 3000;

bool AppConfig::SearchClear = true;

bool AppConfig::NetworkError = true;

bool AppConfig::TcpconnectError = true;

//bool AppConfig::FileSendflag = false;

PASS_BACK_PARM AppConfig::FileInfo = {
    .real_id = 0,
    .filePath = "",
    .sftp_filePath = "",
    .cur_logs_sumnum = 0,
    .cur_logs_number = 0
};

void mySqlDatebase_Init(void)
{
    QString filePath = QString("/home/baolong/Sqls/");
    QDir dir(filePath);
    if(!dir.exists()){
        bool ok = dir.mkpath(filePath);
        if(!ok){
            qWarning() << "SQL filePath error!" << endl;
            return;
        }
    }
    logdb = QSqlDatabase::addDatabase("QSQLITE","myLogs.db");
    logdb.setDatabaseName("/home/baolong/Sqls/myLogs.db");
    if(!logdb.open())
    {
        qWarning() << "myLogs.db open error!" << logdb.lastError();
    }
    //访问数据库的操作主要包括：创建表 向数据库中插入数据、删除数据、更新数据、查询数据
    //对于数据库中的表,通常只需要创建一次,而其他的操作可以重复
    QSqlQuery query_log(logdb);//在创建该对象时，系统自动完成跟数据库的关联

    QString cmd_str_log = QString("SELECT name FROM sqlite_master WHERE type='table' AND name='FILE_LOGS'");
    //查询是否建立了表格，没有建立则建立
    if(!(query_log.exec(cmd_str_log) && query_log.next()))  //如果表格没有被创建
    {
        qWarning() << "FILE_LOGS table does not exist";
        //定义一条创建表的sql语句 表名: MYPARMCONFIG 表中的字段: id  name age
        QString sqlCreate_log = QString("create table FILE_LOGS(id INTEGER PRIMARY KEY,"
                                    "filePath QString, sftp_filePath QString);");
        query_log.exec(sqlCreate_log);
    }

    cmd_str_log = QString("SELECT name FROM sqlite_master WHERE type='table' AND name='FILE_LOGS_INFO'");
    if(!(query_log.exec(cmd_str_log) && query_log.next()))  //如果表格没有被创建
    {
        qWarning() << "FILE_LOGS_INFO table does not exist";
        //定义一条创建表的sql语句 表名: MYPARMCONFIG 表中的字段: id  name age
        QString sqlCreate_log = QString("create table FILE_LOGS_INFO(id INTEGER PRIMARY KEY,"
                                    "cur_logs_sumnum int, cur_logs_number int);");
        query_log.exec(sqlCreate_log);
        QString insert_log = QString("insert into FILE_LOGS_INFO(cur_logs_sumnum,cur_logs_number) "
                                 "values('%1','%2')")
                .arg(0).arg(0);
        query_log.exec(insert_log);
    }
    else
    {
        QString select_all_sql = "select * from FILE_LOGS_INFO";
        query_log.prepare(select_all_sql);
        if(!query_log.exec())
        {
            qWarning() << query_log.lastError();
        }
        else
        {
            while(query_log.next()){
                AppConfig::FileInfo.cur_logs_sumnum = query_log.value(1).toInt();
                AppConfig::FileInfo.cur_logs_number = query_log.value(2).toInt();
            }
        }
    }
}

void insertLog_Sql(QString filePath, QString sftp_filePath)//插入日志
{
    qWarning() << "插入日志,filePath：" << filePath << "sftp_filePath:" << sftp_filePath;
    QSqlQuery query(logdb);

    AppConfig::FileInfo.cur_logs_number++;
    AppConfig::FileInfo.cur_logs_sumnum++;
    AppConfig::FileInfo.filePath = filePath;
    AppConfig::FileInfo.sftp_filePath = sftp_filePath;

    QString cmd = QString("insert into FILE_LOGS values('%1', '%2', '%3')").arg(AppConfig::FileInfo.cur_logs_number)
            .arg(AppConfig::FileInfo.filePath).arg(AppConfig::FileInfo.sftp_filePath);
    if(query.exec(cmd))
    {
        //保存表FILE_LOGS_INFO
        query.prepare("update FILE_LOGS_INFO set cur_logs_number = :cur_logs_number,cur_logs_sumnum = :cur_logs_sumnum where id = :id");
        query.bindValue(":cur_logs_number", AppConfig::FileInfo.cur_logs_number);
        query.bindValue(":cur_logs_sumnum", AppConfig::FileInfo.cur_logs_sumnum);
        query.bindValue(":id", 1);
        query.exec();
        qWarning() << "cur_logs_number = " << AppConfig::FileInfo.cur_logs_number;
    }
    else
    {
        qWarning() << "insertLog_Sql error!";
    }
}

bool deleteLog_Sql(int id)
{
    QSqlQuery query(logdb);    //执行查询语句
    QString cmd = QString("delete from FILE_LOGS where id='%1'").arg(id);
    if(query.exec(cmd)) {
        return true;
    }
    qWarning() << "deleteLog_Sql error!" << id;
    return false;
}

bool clearDir(QString path)
{
    if (path.isEmpty())
    {
        return false;
    }
    QDir dir(path);
    if (!dir.exists())
    {
        return false;
    }
    dir.setFilter(QDir::AllEntries | QDir::NoDotAndDotDot); //设置过滤
    QFileInfoList fileList = dir.entryInfoList(); // 获取所有的文件信息
    //遍历文件信息
    foreach(QFileInfo file, fileList)
    {
        // 是文件，删除
        if (file.isFile())
        {
            file.dir().remove(file.fileName());
        }
        else // 递归删除
        {
            clearDir(file.absoluteFilePath());
            file.dir().rmdir(file.absoluteFilePath());
        }
    }
    dir.rmdir(path);
    //qDebug() << "clearDir path = " << path;
    return true;
}

void Float2str(char* at, float tmp)
{
    union CHAR_FLOAT_UN charFloat;

    charFloat.floatData = tmp;
    at[0] = charFloat.chData[3];//高字节在前
    at[1] = charFloat.chData[2];
    at[2] = charFloat.chData[1];
    at[3] = charFloat.chData[0];
}






















