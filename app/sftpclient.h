#ifndef SFTPCLIENT_H
#define SFTPCLIENT_H

#include <QThread>
#include <QObject>
#include <QFile>
#include <libssh2.h>
#include <libssh2_sftp.h>

#include <QString>
#include <QProcess>
#include "appconfig.h"
//#include <QTcpSocket>
//#include <QAbstractSocket>

//#include <QNetworkAccessManager>
//#include <QNetworkRequest>
//#include <QNetworkReply>

class SFTPClient : public QThread
{
    Q_OBJECT
public:
    explicit SFTPClient(QObject *parent = nullptr);
    ~SFTPClient();

private:
    QString m_host;
    int m_port;
    QString m_username;
    QString m_password;
    LIBSSH2_SESSION *session;
    LIBSSH2_SFTP *sftpSession;

private:
    bool connectToServer();

    bool uploadFile(const QString &localFilePath, const QString &remoteFilePath);

    void compareTime(const QString &inputDate);

    bool isConnected();

    void initLibssh2();

    void cleanup();

    void disconnectFromServer();

    void checkConnection();

    void ConnectToServer();



protected:
    // 重写 run() 函数，线程将执行的代码放在这里
    void run() override;

private slots:
    void Sendfile_sftp(QString filename);

    void SendfileSurplus_sftp();

signals:
    void uploadProgress(qint64 bytesSent, qint64 bytesTotal);

    void uploadFinished(bool success);

    void FeedDog_sig();
};

#endif // SFTPCLIENT_H
