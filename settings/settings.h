#pragma once

#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>

class Settings{
private:
    QJsonDocument m_document;
    bool m_valid = false;
    
public:
    Settings(const QString& path);

    bool isValid();
    int getIntValue(const QString& varName);
    QString getStringValue(const QString& varName);
    bool getBoolValue(const QString& varName);
};