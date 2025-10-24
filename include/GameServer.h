#pragma once
#include <QObject>
#include <QTimer>
#include <random>
#include "Grid.h"
#include "Agent.h"
#include "Physics.h"
#include "DStarLite.h"
#include "CBS.h"
#include "WebSocketServer.h"

namespace pw {

class GameServer : public QObject {
    Q_OBJECT
public:
    GameServer(int w, int h, int nAgents, quint16 port, GridType type = GridType::Square, QObject* parent=nullptr);

    void start();

private slots:
    void tick();

private:
    Grid grid_;
    std::vector<Agent> agents_;
    std::vector<std::pair<int,int>> goals_;
    Physics physics_;
    DStarLite dstar_;
    CBS cbs_;
    WebSocketServer ws_;
    QTimer timer_;
    int tick_{0};
    std::mt19937 rng_{std::random_device{}()};

    void randomizeGoals();
    void replanAll();
};

} // namespace pw
