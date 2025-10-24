#include "Physics.h"
#include <cmath>

namespace pw {

void Physics::simulate(std::vector<Agent*>& agents, float dt, float ww, float wh){
    for (auto* a : agents){
        auto k = a->kin();
        k.x += k.vx * dt;
        k.y += k.vy * dt;
        // clamp to world bounds
        if (k.x < 0) { k.x = 0; k.vx = -k.vx; }
        if (k.y < 0) { k.y = 0; k.vy = -k.vy; }
        if (k.x > ww-1) { k.x = ww-1; k.vx = -k.vx; }
        if (k.y > wh-1) { k.y = wh-1; k.vy = -k.vy; }
        a->setKin(k);
    }
    resolveCollisions(agents);
}

void Physics::resolveCollisions(std::vector<Agent*>& agents, float radius){
    const float r2 = radius*radius;
    for (size_t i=0;i<agents.size();++i){
        for (size_t j=i+1;j<agents.size();++j){
            auto ki = agents[i]->kin();
            auto kj = agents[j]->kin();
            float dx = ki.x - kj.x;
            float dy = ki.y - kj.y;
            float d2 = dx*dx + dy*dy;
            if (d2 < r2 && d2>1e-6f){
                float d = std::sqrt(d2);
                float overlap = (radius - d)*0.5f;
                float nx = dx/d, ny = dy/d;
                ki.x += nx*overlap; ki.y += ny*overlap;
                kj.x -= nx*overlap; kj.y -= ny*overlap;
                agents[i]->setKin(ki);
                agents[j]->setKin(kj);
            }
        }
    }
}

} // namespace pw
