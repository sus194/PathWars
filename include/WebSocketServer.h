#pragma once
#include <QObject>
#include <QWebSocketServer>
#include <QWebSocket>
#include <QTimer>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include "Agent.h"
#include "Grid.h"

namespace pw {

class WebSocketServer : public QObject {
    Q_OBJECT
public:
    WebSocketServer(quint16 port, QObject* parent=nullptr);
    bool start();
    void stop();

    void broadcastState(int tick,
                        const std::vector<Agent>& agents,
                        const std::vector<std::pair<int,int>>& goals);

signals:
    void clientCommandReceived(const QJsonObject&);

private slots:
    void onNewConnection();
    void onTextMessageReceived(const QString& message);
    void onSocketDisconnected();

private:
    QWebSocketServer server_;
    QList<QWebSocket*> clients_;
};

} // namespace pw
