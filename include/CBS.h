#pragma once
#include <deque>
#include <vector>
#include <optional>
#include <unordered_map>
#include "Grid.h"

namespace pw {

// Conflict-Based Search (high-level) interface.
// For brevity, this provides a simple sequential deconfliction baseline;
// extend with full CBS nodes (constraints, binary splits).
class CBS {
public:
    explicit CBS(const Grid* grid);

    // Multi-agent plan: returns per-agent paths (id order).
    // Each path is a deque of (x,y) waypoints (timestep per cell).
    std::vector<std::deque<std::pair<int,int>>> plan(
        const std::vector<std::pair<int,int>>& starts,
        const std::vector<std::pair<int,int>>& goals);

private:
    const Grid* grid_;
};

} // namespace pw
