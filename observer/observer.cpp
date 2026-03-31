#include "observer.h"

Observer::Observer(const QString& address, int port, QObject* parent) : QObject(parent), m_address{address}, m_port{port}{
    createUserList();

    m_timerUserList = new QTimer(this);

    connect(this, &Observer::sig_disconnected, this, [&]{
        reconnect();
    });
    connect(m_timerUserList, &QTimer::timeout, this, [&]{        
        sendUserList();
    });

    reconnect();
}

Observer::~Observer(){
    if(m_socket){
        m_socket->deleteLater();
    }
}

void Observer::reconnect(){
    if(m_socket){
        m_socket->deleteLater();
    }
    m_socket = new QTcpSocket();
    connect(m_socket, &QTcpSocket::connected, this, [&]{
        qInfo() << "Connected to server on port" << m_port;
        sendHello();
    });
    connect(m_socket, &QTcpSocket::readyRead, this, &Observer::slot_readyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, [&]{
        qWarning() << "Disconnected from server";
        m_timerUserList->stop();
        emit sig_disconnected();
    });
    m_socket->connectToHost(QHostAddress(m_address), m_port);
}

void Observer::sendHello(){
    QByteArray data(sizeof(MSG_1), 0);
    MSG_1* msg = reinterpret_cast<MSG_1*>(data.data());
    msg->head.word = MSG::WORD;
    msg->head.type = 1;
    msg->head.sender = 1;
    msg->head.receiver = 1;
    msg->head.size = sizeof(MSG_1);

    msg->head.utc = QDateTime::currentSecsSinceEpoch();
    msg->head.msec = QDateTime::currentMSecsSinceEpoch() % 1000;
    msg->head.crc = fletcher16(reinterpret_cast<uint8_t*>(data.data()), sizeof(MSG_1));

    m_socket->write(data);
    qInfo() << "Sending Hello message";
}

void Observer::sendUserList(){
    QByteArray data(sizeof(MSG_2), 0);
    MSG_2* msg = reinterpret_cast<MSG_2*>(data.data());
    msg->head.word = MSG::WORD;
    msg->head.type = 2;
    msg->head.sender = 1;
    msg->head.receiver = 100;
    msg->head.size = sizeof(MSG_2);

    for(int i = 0; i < MSG::MAX_USERS; ++i){
        int j = 0;
        for(; j < m_users[i].size(); ++j){
            if(j >= MSG::NAME_LEN){
                break;
            }
            msg->userList[i].name[j] = m_users[i][j].toLatin1();
        }
        while(j != MSG::NAME_LEN){
            msg->userList[i].name[j] = 0;
            ++j;
        }
    }

    msg->head.utc = QDateTime::currentSecsSinceEpoch();
    msg->head.msec = QDateTime::currentMSecsSinceEpoch() % 1000;
    msg->head.crc = fletcher16(reinterpret_cast<uint8_t*>(data.data()), sizeof(MSG_2));

    m_socket->write(data);
    qInfo() << "Send User List";

    createUserList();
}

void Observer::processMessage(QByteArray& message){
    MSG_Header* head = reinterpret_cast<MSG_Header*>(message.data());
    switch(head->type){
    case 1:
        qInfo() << "Processing MSG_1";
        if(head->receiver == 1){
            qInfo() << "Registered as abonent" << head->receiver;
            m_timerUserList->start(5000);
        }
        else{
            qWarning() << "Connection was rejected";
        }
        break;
    case 3:
    {
        qInfo() << "Processing MSG_3";
        if(head->sender < static_cast<uint16_t>(MSG::ABONENT_SENDER::USER_1) || head->sender > static_cast<uint16_t>(MSG::ABONENT_SENDER::USER_24)){
            qWarning() << "Sender" << head->sender << "is unknown";
            return;
        }
        MSG_3* msg = reinterpret_cast<MSG_3*>(message.data());
        QString name;
        for(int i = 0; i < MSG::NAME_LEN; ++i){
            if(msg->userName.name[i] == 0){
                break;
            }
            name.push_back(QChar(msg->userName.name[i]));
        }
        m_users[head->sender - static_cast<uint16_t>(MSG::ABONENT_SENDER::USER_1)] = name;
        qInfo() << "User" << head->sender << "-" << name;
        break;
    }
    default:
        qInfo() << "Processing of messsage type" << head->type << "not implemented";
    }
}

void Observer::createUserList(){
    m_users.clear();
    for(int i = 0; i < MSG::MAX_USERS; ++i){
        m_users.push_back("");
    }
}

void Observer::slot_readyRead(){
    m_buffer.append(m_socket->readAll());
    QByteArray::iterator eraseIter = m_buffer.begin();
    
    while(true){
        if(m_buffer.size() < sizeof(MSG::WORD)){
            break;
        }

        uint32_t word = *(reinterpret_cast<uint32_t*>(m_buffer.data()));
        if(word != MSG::WORD){
            eraseIter += sizeof(MSG::WORD);
            m_buffer.erase(m_buffer.begin(), eraseIter);
            eraseIter = m_buffer.begin();
            continue;
        }

        if(m_buffer.size() < sizeof(MSG_Header)){
            break;
        }

        MSG_Header* head = reinterpret_cast<MSG_Header*>(m_buffer.data());
        if(head->size > m_buffer.size()){
            break;
        }

        QByteArray message(m_buffer.data(), head->size);
        processMessage(message);
        eraseIter += head->size;
        m_buffer.erase(m_buffer.begin(), eraseIter);
        eraseIter = m_buffer.begin();
    }
}