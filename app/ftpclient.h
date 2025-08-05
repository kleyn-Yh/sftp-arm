#ifndef FTPCLIENT_H
#define FTPCLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QFile>
#include <QUrl>
#include <QMessageBox>

class FtpClient: public QObject
{
    Q_OBJECT
public:
    explicit FtpClient(QObject *parent = nullptr);

    void uploadFile(const QString &filePath);


private slots:
    void onUploadFinished(QNetworkReply *reply);

private:
    QNetworkAccessManager *networkManager;
};

#endif // FTPCLIENT_H
