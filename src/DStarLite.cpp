#include "DStarLite.h"
#include <queue>
#include <cmath>
#include <unordered_set>

namespace pw {

DStarLite::DStarLite(const Grid* grid) : grid_(grid) {}

static float h(int x1,int y1,int x2,int y2){
    return std::abs(x1-x2)+std::abs(y1-y2);
}

std::deque<std::pair<int,int>> DStarLite::plan(int sx, int sy, int gx, int gy){
    struct Node{int x,y; float g,f; int px,py;};
    auto cmp = [](const Node&a, const Node&b){return a.f>b.f;};
    std::priority_queue<Node,std::vector<Node>,decltype(cmp)> pq(cmp);
    std::unordered_map<long long, Node> best;
    auto key=[&](int x,int y){return (static_cast<long long>(y)<<32) | (x & 0xffffffffLL);};

    Node start{sx,sy,0.0f,h(sx,sy,gx,gy),-1,-1};
    pq.push(start); best[key(sx,sy)]=start;
    std::unordered_set<long long> closed;

    while(!pq.empty()){
        Node cur = pq.top(); pq.pop();
        if (cur.x==gx && cur.y==gy){
            std::deque<std::pair<int,int>> path;
            long long k = key(cur.x,cur.y);
            while (k!=key(sx,sy)){
                path.emplace_front(cur.x,cur.y);
                auto p = best[k];
                k = key(p.px,p.py);
                cur = best[k];
            }
            return path;
        }
        long long ck = key(cur.x,cur.y);
        if (closed.count(ck)) continue;
        closed.insert(ck);
        for (const auto& n : grid_->neighbors(cur.x,cur.y)){
            if (!n.walkable) continue;
            float ng = cur.g + n.cost;
            long long nk = key(n.x,n.y);
            auto it = best.find(nk);
            if (it==best.end() || ng < it->second.g){
                Node nn{n.x, n.y, ng, ng + h(n.x,n.y,gx,gy), cur.x, cur.y};
                best[nk]=nn;
                pq.push(nn);
            }
        }
    }
    return {};
}

void DStarLite::notifyCellChanged(int, int){ /* TODO: incremental repair */ }

} // namespace pw
