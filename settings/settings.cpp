#include "settings.h"

Settings::Settings(const QString& path){
    QFile file(path);
    if(file.open(QIODevice::ReadOnly)){
        m_valid = true;
    }
    else{
        return;
    }
    QByteArray data = file.readAll();
    m_document = QJsonDocument::fromJson(data);
    if(m_document.isNull() || !m_document.isObject()){
        m_valid = false;
    }
}

bool Settings::isValid(){
    return m_valid;
}

int Settings::getIntValue(const QString& varName){
    int result = 0;
    if(m_valid){
        QJsonObject obj = m_document.object();
        QJsonValue value = obj.value(varName);
        result = value.toInt();
    }
    return result;
}

QString Settings::getStringValue(const QString& varName){
    QString result;
    if(m_valid){
        QJsonObject obj = m_document.object();
        QJsonValue value = obj.value(varName);
        result = value.toString();
    }
    return result;
}

bool Settings::getBoolValue(const QString& varName){
    bool result = false;
    if(m_valid){
        QJsonObject obj = m_document.object();
        QJsonValue value = obj.value(varName);
        result = value.toBool();
    }
    return result;
}