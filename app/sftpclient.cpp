#include "sftpclient.h"

#include <QDebug>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

SFTPClient::SFTPClient(QObject *parent)
    : QThread(parent),session(nullptr),sftpSession(nullptr)
{
    m_host = "172.20.105.215";
    m_port = 2022;
    m_username = "bkzs";
    m_password = "SnY2BLfKWT8VH5";
//    m_host = "139.159.199.101";
//    m_port = 15004;
//    m_username = "ahzs";
//    m_password = "ahzstest123";
    qInfo() << m_host;
}
/*
 * @功	能	重写 run() 函数
 * @参	数	无
 * */
void SFTPClient::run()
{
    qInfo() << "sftpclient Thread started in thread:" << QThread::currentThreadId();
    /* 连接到SFTP服务器 */
    /* 连接到SFTP服务器 */
    if(!connectToServer())
    {
        qInfo() << "连接SFTP服务器失败";
    }
    while(true)
    {
        qInfo() << "sftp running...";

        checkConnection();  //检查网络连接

        if(AppConfig::NetworkError == true)
        {
            qWarning() << "SFTP网络异常！！";
            ConnectToServer();
        }
        emit FeedDog_sig();
        msleep(10000);      //10s循环
    }

    qInfo() << "sftpclient Thread ended in thread:" << QThread::currentThreadId();
}

SFTPClient::~SFTPClient()
{
    cleanup();
}
/*
 * @功	能	连接服务器槽函数
 * @参	数	文件路径，天数
 * */
void SFTPClient::ConnectToServer()
{
    if(connectToServer())
    {
        qInfo() << "连接SFTP服务器成功...";
    }
    else
    {
        qInfo() << "连接SFTP服务器失败...";
    }
}
/*
 * @功	能	连接服务器
 * @参	数	文件路径，天数
 * */
bool SFTPClient::connectToServer()
{
    struct sockaddr_in sin;
    struct hostent *host;

    initLibssh2();
    qDebug() << "initLibssh2 初始化结束";

//    QTcpSocket socket;
//    // 设置非阻塞模式

//    socket.connectToHost(m_host, m_port);
//    if (!socket.waitForConnected(8000)) // 设置最大等待时间为8秒
//    {
//        qDebug() << "Failed to connect:" << socket.errorString();
//        return false;
//    }
    //Resolve hostname
    host = gethostbyname(m_host.toStdString().c_str());
    if(!host)
    {
        qDebug() << "Failed to resolve hostname";
        return false;
    }

    //Create socket and connect
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sin.sin_family = AF_INET;
    sin.sin_port = htons(m_port);
    sin.sin_addr.s_addr = *(long*)(host->h_addr);
    qDebug() << "connect 开始" << endl;
    //是全局的网络连接函数，确保传递的是正确的参数类型。::connect()
    if(::connect(sock,(struct sockaddr*)(&sin),sizeof(struct sockaddr_in)) != 0)
    {
        qDebug() << "连接到SFTP服务器失败..." << endl;
        close(sock);
        return false;
    }

    qDebug() << "connect 结束" << endl;
    // Create a session
    session = libssh2_session_init();
    if (!session)
    {
        qWarning() << "Unable to initialize SSH session";
        return false;
    }
//    libssh2_socket_t sock = socket.socketDescriptor();
    if (libssh2_session_handshake(session, sock))
    {
        qWarning() << "SSH handshake failed";
        return false;
    }

    // Authenticate with username and password
    if (libssh2_userauth_password(session, m_username.toStdString().c_str(), m_password.toStdString().c_str()))
    {
        qWarning() << "Authentication failed";
        return false;
    }

    // Start an SFTP session
    sftpSession = libssh2_sftp_init(session);
    if (!sftpSession) {
        qWarning() << "Failed to initialize SFTP session";
        return false;
    }

    libssh2_session_set_timeout(session, 8000);

    qInfo() << "Connected to SFTP server";
    AppConfig::NetworkError = false;

    return true;
}
/*
 * @功	能	设置系统时间
 * @参	数	无
 * */
void SFTPClient::compareTime(const QString &inputDate)
{
    QStringList arg;
    // 解析输入时间字符串为 QDateTime 对象
    QDateTime inputDateTime = QDateTime::fromString(inputDate, "yyyyMMddhhmmss");
    if (!inputDateTime.isValid()) {
        qDebug() << "Invalid input date format.";
        return;
    }
    QString setDateTime = inputDateTime.toString("yyyy-MM-dd hh:mm:ss");
    QString setDateTime2 = inputDateTime.toString("yyyy-MM-dd hh:mm");
    QDateTime compareTime = QDateTime::fromString(setDateTime2, "yyyy-MM-dd hh:mm");
    if (!compareTime.isValid()) {
        qDebug() << "Invalid input date format 2.";
        return;
    }

    // 获取当前时间
    QDateTime currentDateTime = QDateTime::currentDateTime();
    // 将当前时间的秒和毫秒部分设置为0，只比较到分钟
    currentDateTime.setTime(QTime(currentDateTime.time().hour(), currentDateTime.time().minute()));
    // 比较时间
    if (compareTime != currentDateTime) {
        arg << "-s" << setDateTime;
        QProcess::execute("date", arg);

        arg.clear();
        arg << "-w";
        QProcess::execute("hwclock", arg);

        arg.clear();
        arg << "-w" << "-f" << "/dev/rtc0";
        QProcess::execute("hwclock", arg);
    }
}
/*
 * @功	能	发送文件到sftp服务器
 * @参	数	无
 * */
void SFTPClient::Sendfile_sftp(QString filename)
{
    QString filePath = QString("/home/baolong/send_file/%1").arg(filename); // 音频文件路径

    QString file_date;
    QString file_time;

    QFile file(filePath);

    int underscorePos = filename.indexOf('_');
    if (underscorePos != -1) {
        file_date = filename.mid(underscorePos + 1, 8);  // 提取 "_" 后的 8 个字符
        file_time = filename.mid(underscorePos + 1, 14);
        // 调用比较函数
        compareTime(file_time);

    } else {
        qWarning() << "No underscore found!";
    }
    QString sftp_filePath = QString("/DATAROOT/%1/%2").arg(file_date).arg(filename);
    qInfo() << "sftp_filePath:" << sftp_filePath;
    if(!uploadFile(filePath, sftp_filePath))
    {
        // 没有发送成功的文件插入数据库中
        //insertLog_Sql(filePath, sftp_filePath);
        qInfo() << "文件上传失败，文件路径：" << filePath << endl;
    }
    else
    {
        // 删除文件
        if (file.exists()) {
            if (!file.remove()) {
                qInfo() << "文件删除失败，文件路径：" << filePath << endl;
            }
            else
            {
                qInfo() << "文件删除成功，文件路径：" << filePath << endl;
            }
        }
        //SendfileSurplus_sftp();//继续发送文件夹中的文件
    }
}
void SFTPClient::SendfileSurplus_sftp()
{
    // 设置文件夹路径
    QString folderPath = "/home/baolong/send_file";
    // 创建 QDir 对象
    QDir dir(folderPath);
    // 设置过滤条件（例如只获取文件，排除子目录）
    dir.setFilter(QDir::Files);
    // 获取文件夹中的文件列表
    QStringList files = dir.entryList();
    // 检查是否有文件，并输出第一个文件的路径
    if (!files.isEmpty())
    {
        qDebug() << "第一个文件是:" << files.first();
        QString filename = files.first();
        QString filePath = QString("/home/baolong/send_file/%1").arg(filename); // 音频文件路径

        QString file_date;

        QFile file(filePath);

        int underscorePos = filename.indexOf('_');
        if (underscorePos != -1) {
            file_date = filename.mid(underscorePos + 1, 8);  // 提取 "_" 后的 8 个字符
        } else {
            qWarning() << "No underscore found!";
        }
        QString sftp_filePath = QString("/DATAROOT/%1/%2").arg(file_date).arg(filename);
        qInfo() << "sftp_filePath:" << sftp_filePath;
        if(!uploadFile(filePath, sftp_filePath))
        {
            qInfo() << "文件上传失败，文件路径：" << filePath << endl;
        }
        else
        {
            // 删除文件
            if (file.exists()) {
                if (!file.remove()) {
                    qInfo() << "文件删除失败，文件路径：" << filePath << endl;
                }
                else
                {
                    qInfo() << "文件删除成功，文件路径：" << filePath << endl;
                }
            }
        }
    } else {
        qDebug() << "文件夹中没有文件...";
        return;
    }
}
/*
 * @功	能	发送文件到sftp服务器
 * @参	数	无
 * */
bool SFTPClient::uploadFile(const QString &localFilePath, const QString &remoteFilePath)
{
    if (!isConnected()) {
        AppConfig::NetworkError = true;
        qWarning() << "Not connected to SFTP server!";
        cleanup();
        return false;
    }
    if(!sftpSession)
    {
        qWarning() << "SFTP session initialized";
        return false;
    }

    QFile localFile(localFilePath);
    if (!localFile.open(QIODevice::ReadOnly))
    {
        qWarning() << "Failed to open local file";
        return false;
    }
    // 创建远程文件
    LIBSSH2_SFTP_HANDLE *sftpHandle = libssh2_sftp_open(sftpSession, remoteFilePath.toStdString().c_str(),
                                         LIBSSH2_FXF_WRITE  | LIBSSH2_FXF_CREAT  | LIBSSH2_FXF_TRUNC,
                                         LIBSSH2_SFTP_S_IRUSR | LIBSSH2_SFTP_S_IWUSR );
    if (!sftpHandle)
    {
        qWarning() << localFilePath;
        qWarning() << remoteFilePath;
        char *error_msg = nullptr;
        int error_len = 0;
        libssh2_session_last_error(session, &error_msg, &error_len, 0);
        qWarning() << "Faild to open remote file" << QString(error_msg);
        return false;
    }
    char buffer[1024*40];
    qint64 bytesRead;
    qint64 totalBytes = localFile.size();
    qint64 bytesSent = 0;
    int value = 0;
    static int value_last = 0;
    while ((bytesRead = localFile.read(buffer, sizeof(buffer))) > 0)
    {
        char *ptr = buffer;
        while(bytesRead > 0)
        {
            int rc = libssh2_sftp_write(sftpHandle, buffer, bytesRead);
            if (rc < 0)
            {
                AppConfig::NetworkError = true;
                qWarning() << "Failed to write data:" << rc << bytesRead;
                libssh2_sftp_close(sftpHandle);
                return false;
            }
            ptr += rc;
            bytesRead -= rc;
            bytesSent += rc;
            //文件上传的进度
            value = (float)bytesSent/(float)totalBytes*100;
            if((value_last != value) && (value%10 == 0))
            {
                value_last = value;
                qDebug() << "文件上传进度:" << value << "%";
            }
        }
    }
    localFile.close();
    libssh2_sftp_close(sftpHandle);

    qInfo() << "发送文件到sftp服务器，文件路径：" << localFilePath;

    return true;
}
void SFTPClient::disconnectFromServer()
{
    if (sftpSession) {
        libssh2_sftp_shutdown(sftpSession);
        sftpSession = nullptr;
    }

    if (session) {
        libssh2_session_disconnect(session, "Normal Shutdown");
        libssh2_session_free(session);
        session = nullptr;
    }

    libssh2_exit();
}

void SFTPClient::checkConnection()
{
    if (session && libssh2_session_last_errno(session) != 0)
    {
        AppConfig::NetworkError = true;
        qWarning() << "Connection lost!";
        disconnectFromServer();
    }
}

bool SFTPClient::isConnected()
{
    return session != nullptr && libssh2_session_last_errno(session) == 0;
}

void SFTPClient::initLibssh2()
{
    if(libssh2_init(0) != 0)
    {
        qWarning() << "libssh2 initialization failed";
        return;
    }
}
void SFTPClient::cleanup()
{
    if (sftpSession) {
        libssh2_sftp_shutdown(sftpSession);
        sftpSession = nullptr;
    }

    if (session) {
        libssh2_session_disconnect(session, "Normal Shutdown");
        libssh2_session_free(session);
        session = nullptr;
    }

    libssh2_exit();
}









