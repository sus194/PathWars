#pragma once
#include <vector>
#include <deque>
#include <optional>
#include <cstdint>
#include "Grid.h"

namespace pw {

struct Kinematics {
    float x{0}, y{0};
    float vx{0}, vy{0};
    float max_speed{1.0f};
};

class Agent {
public:
    Agent(int id, int x, int y);

    int id() const noexcept { return id_; }
    std::pair<int,int> gridPos() const noexcept { return {gx_, gy_}; }
    void setGoal(int gx, int gy);
    std::optional<std::pair<int,int>> goal() const { return goal_; }

    void setPath(const std::deque<std::pair<int,int>>& p);
    bool stepOnGrid(); // consumes next waypoint if any

    // physics pose (for viewer)
    const Kinematics& kin() const noexcept { return kin_; }
    void setKin(const Kinematics& k) { kin_ = k; }

private:
    int id_;
    int gx_, gy_;
    std::optional<std::pair<int,int>> goal_;
    std::deque<std::pair<int,int>> path_;
    Kinematics kin_;
};

} // namespace pw
