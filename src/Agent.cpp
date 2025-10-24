#include "Agent.h"

namespace pw {

Agent::Agent(int id, int x, int y) : id_(id), gx_(x), gy_(y) {
    kin_.x = static_cast<float>(x);
    kin_.y = static_cast<float>(y);
}

void Agent::setGoal(int gx, int gy) {
    goal_ = std::make_pair(gx,gy);
}

void Agent::setPath(const std::deque<std::pair<int,int>>& p){
    path_ = p;
}

bool Agent::stepOnGrid(){
    if (path_.empty()) return false;
    auto [nx, ny] = path_.front();
    path_.pop_front();
    gx_ = nx; gy_ = ny;
    kin_.x = static_cast<float>(gx_);
    kin_.y = static_cast<float>(gy_);
    return true;
}

} // namespace pw
