#include "WebSocketServer.h"

namespace pw {

WebSocketServer::WebSocketServer(quint16 port, QObject* parent)
    : QObject(parent), server_(QStringLiteral("PathWarsServer"),
      QWebSocketServer::NonSecureMode)
{
    server_.listen(QHostAddress::Any, port);
    connect(&server_, &QWebSocketServer::newConnection,
            this, &WebSocketServer::onNewConnection);
}

bool WebSocketServer::start(){
    return server_.isListening();
}

void WebSocketServer::stop(){
    for (auto* c : clients_) { c->close(); c->deleteLater(); }
    clients_.clear();
    server_.close();
}

void WebSocketServer::broadcastState(int tick,
                        const std::vector<Agent>& agents,
                        const std::vector<std::pair<int,int>>& goals){
    QJsonObject root;
    root["type"] = "state";
    root["tick"] = tick;
    QJsonArray A;
    for (const auto& a : agents){
        QJsonObject j;
        j["id"] = a.id();
        j["x"] = a.kin().x;
        j["y"] = a.kin().y;
        A.push_back(j);
    }
    root["agents"] = A;
    QJsonArray G;
    for (auto g : goals){
        QJsonObject j; j["x"]=g.first; j["y"]=g.second; G.push_back(j);
    }
    root["goals"] = G;
    auto bytes = QJsonDocument(root).toJson(QJsonDocument::Compact);
    for (auto* c : clients_) c->sendTextMessage(QString::fromUtf8(bytes));
}

void WebSocketServer::onNewConnection(){
    auto* socket = server_.nextPendingConnection();
    connect(socket, &QWebSocket::textMessageReceived, this, &WebSocketServer::onTextMessageReceived);
    connect(socket, &QWebSocket::disconnected, this, &WebSocketServer::onSocketDisconnected);
    clients_.append(socket);
}

void WebSocketServer::onTextMessageReceived(const QString& message){
    QJsonParseError err;
    auto doc = QJsonDocument::fromJson(message.toUtf8(), &err);
    if (err.error == QJsonParseError::NoError && doc.isObject()){
        emit clientCommandReceived(doc.object());
    }
}

void WebSocketServer::onSocketDisconnected(){
    auto* s = qobject_cast<QWebSocket*>(sender());
    clients_.removeAll(s);
    s->deleteLater();
}

} // namespace pw
