#include "CBS.h"
#include "DStarLite.h"
#include <deque>

namespace pw {

CBS::CBS(const Grid* grid) : grid_(grid) {}

std::vector<std::deque<std::pair<int,int>>> CBS::plan(
    const std::vector<std::pair<int,int>>& starts,
    const std::vector<std::pair<int,int>>& goals)
{
    // Baseline: plan independently with A* (via D* Lite stub) and
    // do naive time-shifting to reduce collisions.
    std::vector<std::deque<std::pair<int,int>>> paths;
    DStarLite astar(grid_);
    for (size_t i=0;i<starts.size();++i){
        auto p = astar.plan(starts[i].first, starts[i].second, goals[i].first, goals[i].second);
        // naive stagger
        for (size_t j=0;j<i;++j) p.emplace_front(starts[i]);
        paths.push_back(std::move(p));
    }
    return paths;
}

} // namespace pw
