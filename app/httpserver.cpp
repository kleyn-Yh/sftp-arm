#include "httpserver.h"
#include "appconfig.h"

#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>

#include<QNetworkAccessManager>
#include<QNetworkRequest>

HttpServer::HttpServer(QObject *parent)
    : HttpRequestHandler{parent}
{
    QString configFileName=":/new/http/webapp.ini";     //已经创建成功的文件
    QSettings* listenerSettings=new QSettings(configFileName, QSettings::IniFormat, this);
    listenerSettings->beginGroup("listener");	//新增代码

    new stefanfrings::HttpListener(listenerSettings, this, this);	//新增代码
}

void HttpServer::service(stefanfrings::HttpRequest &request, stefanfrings::HttpResponse &response)
{
    bool config_flag = false;       //传参是否正确
//    QByteArray path = request.getPath();        //获取客户端或者网页端请求的URL
//    QByteArray body= request.getBody();         //获取body参数,正文
    QByteArray method = request.getMethod();    //获取请求方法 GET\POST
    QString fileName = request.getParameter("file"); //取参方式
    //qDebug() << "body: " << body <<endl;
    if(method.contains("POST"))
    {
        QTemporaryFile *poraryfile = request.getUploadedFile("file");

        if(!poraryfile || !poraryfile->open())
        {
            qWarning() << "临时文件无效或未打开";
            return;
        }
        else
        {
            QString filePath = QString("/home/baolong/send_file/");
            QDir dir(filePath);
            if (!dir.exists())
            {
                if (!dir.mkpath("."))
                {
                    qWarning() << "Failed to create directory:" << filePath;
                }
            }
            QFile file(filePath+fileName);// 创建 QFile 对象
            if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
                qWarning() << "无法打开文件:" << file.errorString();
                return;
            }
            // 从临时文件读取数据并写入持久性文件
            poraryfile->seek(0); // 移动到临时文件开头
            QByteArray data = poraryfile->readAll();
            file.write(data);
            // 关闭文件
            file.close();
            qInfo() << "文件接收完成，等待发送...";
            emit sendfileTosftp(fileName);
            if(AppConfig::NetworkError == false)
            {
                config_flag = true;
            }
            else
            {
                config_flag = false;
            }
        }
    }

    if(config_flag){
        response.write("HTTP OK");
    }else{
        response.setStatus(404,"HTTP BADREQUEST");
        response.write("HTTP BADREQUEST");
    }
}











