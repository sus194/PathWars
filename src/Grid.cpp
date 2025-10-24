#include "Grid.h"
#include <stdexcept>

namespace pw {

Grid::Grid(int w, int h, GridType type) : w_(w), h_(h), type_(type) {
    cells_.resize(w_ * h_);
    for (int y=0; y<h_; ++y) {
        for (int x=0; x<w_; ++x) {
            auto& c = cells_[y*w_ + x];
            c.x = x; c.y = y;
        }
    }
}

bool Grid::inBounds(int x, int y) const noexcept {
    return x>=0 && x<w_ && y>=0 && y<h_;
}

const Cell& Grid::at(int x, int y) const {
    if (!inBounds(x,y)) throw std::out_of_range("Grid::at const");
    return cells_[y*w_ + x];
}
Cell& Grid::at(int x, int y) {
    if (!inBounds(x,y)) throw std::out_of_range("Grid::at");
    return cells_[y*w_ + x];
}

std::vector<Cell> Grid::neighbors(int x, int y) const {
    static const int dx4[4] = {1,-1,0,0};
    static const int dy4[4] = {0,0,1,-1};
    std::vector<Cell> out;
    for (int k=0;k<4;++k){
        int nx = x+dx4[k], ny = y+dy4[k];
        if (inBounds(nx,ny) && at(nx,ny).walkable) out.push_back(at(nx,ny));
    }
    return out;
}

void Grid::setObstacle(int x, int y, bool blocked){
    if (!inBounds(x,y)) return;
    at(x,y).walkable = !blocked;
}

void Grid::setCost(int x, int y, float cost){
    if (!inBounds(x,y)) return;
    at(x,y).cost = cost;
}

} // namespace pw
