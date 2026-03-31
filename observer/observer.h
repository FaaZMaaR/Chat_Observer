#pragma once

#include <QTcpSocket>
#include <QDateTime>
#include <QTimer>
#include "../protocol/protocol_common.h"

class Observer : public QObject{
Q_OBJECT

private:
    QString m_address;
    int m_port;
    QTcpSocket* m_socket = nullptr;
    QTimer* m_timerUserList;
    QList<QString> m_users;
    QByteArray m_buffer;

    void reconnect();
    void sendHello();
    void sendUserList();
    void processMessage(QByteArray& message);
    void createUserList();

public:
    Observer(const QString& address, int port, QObject* parent = nullptr);
    ~Observer();

private slots:
    void slot_readyRead();

signals:
    void sig_disconnected();
};