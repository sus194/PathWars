#include <cassert>
#include "Grid.h"
#include "DStarLite.h"
using namespace pw;

int main(){
    Grid g(10,10);
    g.setObstacle(5,5, true);
    DStarLite d(&g);
    auto path = d.plan(0,0, 9,9);
    // Should find some path even with a single obstacle
    assert(!path.empty());
    return 0;
}
