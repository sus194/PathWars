#include "GameServer.h"
#include <QDateTime>
#include <QCommandLineParser>
#include <QCoreApplication>
#include <algorithm>

namespace pw {

GameServer::GameServer(int w, int h, int nAgents, quint16 port, GridType type, QObject* parent)
    : QObject(parent),
      grid_(w,h,type),
      dstar_(&grid_),
      cbs_(&grid_),
      ws_(port, this)
{
    agents_.reserve(nAgents);
    for (int i=0;i<nAgents;++i){
        agents_.emplace_back(i, i%w, i%h);
    }
    randomizeGoals();
    connect(&timer_, &QTimer::timeout, this, &GameServer::tick);
    connect(&ws_, &WebSocketServer::clientCommandReceived, this, [this](const QJsonObject& obj){
        if (obj.value("type").toString()=="command"){
            int id = obj.value("agent").toInt();
            auto g = obj.value("goal").toObject();
            if (id>=0 && id<(int)agents_.size()){
                agents_[id].setGoal(g.value("x").toInt(), g.value("y").toInt());
                replanAll();
            }
        }
    });
}

void GameServer::start(){
    ws_.start();
    timer_.start(50); // 20 Hz
    replanAll();
}

void GameServer::randomizeGoals(){
    std::uniform_int_distribution<int> dx(0, grid_.width()-1);
    std::uniform_int_distribution<int> dy(0, grid_.height()-1);
    goals_.clear();
    for (size_t i=0;i<agents_.size();++i){
        goals_.emplace_back(dx(rng_), dy(rng_));
        agents_[i].setGoal(goals_[i].first, goals_[i].second);
    }
}

void GameServer::replanAll(){
    std::vector<std::pair<int,int>> starts, goals;
    for (auto& a : agents_) {
        auto [x,y] = a.gridPos();
        starts.emplace_back(x,y);
    }
    for (auto& g : goals_) goals.push_back(g);

    auto paths = cbs_.plan(starts, goals);
    for (size_t i=0;i<agents_.size() && i<paths.size(); ++i){
        agents_[i].setPath(paths[i]);
    }
}

void GameServer::tick(){
    ++tick_;
    // advance grid steps
    for (auto& a : agents_) { a.stepOnGrid(); }

    // physics (view only)
    std::vector<Agent*> ptrs;
    for (auto& a : agents_) ptrs.push_back(&a);
    physics_.simulate(ptrs, 0.05f, (float)grid_.width(), (float)grid_.height());

    if (tick_ % 10 == 0) {
        replanAll(); // emulate dynamic replanning
    }

    ws_.broadcastState(tick_, agents_, goals_);
}

} // namespace pw
