#include "ftpclient.h"

FtpClient::FtpClient(QObject *parent) : QObject(parent) {
    networkManager = new QNetworkAccessManager(this);
}

void FtpClient::uploadFile(const QString &filePath) {
    QFile *file = new QFile(filePath);
    if (!file->open(QIODevice::ReadOnly)) {
        QMessageBox::warning(nullptr, "Error", "Cannot open file for reading.");
        delete file;
        return;
    }

    // 创建FTP请求
    QNetworkRequest request(QUrl("ftp://test:yanghe@10.10.10.108/audio.wav"));
    request.setRawHeader("Content-Type", "application/octet-stream");
    // 发送PUT请求上传文件
    QNetworkReply *reply = networkManager->put(request, file);

    // 连接信号
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        onUploadFinished(reply);
    });
}

void FtpClient::onUploadFinished(QNetworkReply *reply) {
    if (reply->error() != QNetworkReply::NoError) {
        QMessageBox::warning(nullptr, "Error", reply->errorString());
    } else {
        QMessageBox::information(nullptr, "Success", "File uploaded successfully.");
    }
    reply->deleteLater();
}
