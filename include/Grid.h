#pragma once
#include <vector>
#include <optional>
#include <cstdint>

namespace pw {

enum class GridType { Square, Hex };

struct Cell {
    int x{0}, y{0};
    bool walkable{true};
    float cost{1.0f};
};

struct Pose {
    int x{0}, y{0};
};

class Grid {
public:
    Grid(int w, int h, GridType type = GridType::Square);

    int width() const noexcept { return w_; }
    int height() const noexcept { return h_; }
    GridType type() const noexcept { return type_; }

    bool inBounds(int x, int y) const noexcept;
    const Cell& at(int x, int y) const;
    Cell& at(int x, int y);

    std::vector<Cell> neighbors(int x, int y) const;
    void setObstacle(int x, int y, bool blocked);
    void setCost(int x, int y, float cost);

private:
    int w_, h_;
    GridType type_;
    std::vector<Cell> cells_;
};

} // namespace pw
