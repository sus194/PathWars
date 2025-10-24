#pragma once
#include <vector>
#include "Agent.h"

namespace pw {

class Physics {
public:
    // simple Euler integration + elastic collision separation
    void simulate(std::vector<Agent*>& agents, float dt, float world_w, float world_h);

    // naive circle-circle collision resolve
    static void resolveCollisions(std::vector<Agent*>& agents, float radius = 0.4f);
};

} // namespace pw
