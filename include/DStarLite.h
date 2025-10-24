#pragma once
#include <vector>
#include <deque>
#include <unordered_map>
#include <optional>
#include "Grid.h"

namespace pw {

// Minimal D* Lite interface for dynamic replanning on Grid
class DStarLite {
public:
    explicit DStarLite(const Grid* grid);

    // Computes (or repairs) a path from (sx,sy) to (gx,gy).
    // Returns empty deque if no path.
    std::deque<std::pair<int,int>> plan(int sx, int sy, int gx, int gy);

    // Notify algorithm that a cell changed (e.g., obstacle toggled)
    void notifyCellChanged(int x, int y);

private:
    const Grid* grid_;
    // Internal structures (keys, rhs/g, priority queue) are omitted for brevity.
    // The provided plan() currently runs a basic A*; extend to full D* Lite.
};

} // namespace pw
