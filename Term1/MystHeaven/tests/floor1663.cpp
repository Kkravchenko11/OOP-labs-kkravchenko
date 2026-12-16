#include "../core/WorldMap.h"
#include "../core/PlayerMovement.h"
#include <cassert>
#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    for (int l = 1; l <= 4; ++l)
    {
        assert(WorldMap::GapCount(l) == 0);
        float w = WorldMap::Width(l);
        for (int x = 0; x < w; ++x)
            assert(!WorldMap::IsGap(l, x));
        PlayerMovement p(0, 500, 40, 60);
        p.SetLevel(l);
        for (int i = 0; i < int(w / 260 * 60) + 60; ++i)
        {
            p.Update(1.f / 60, false, true, w);
            assert(p.IsGrounded());
            assert(!p.HasFallen());
            assert(std::abs(p.GetY() + 60 - 500) < .01);
        }
        assert(p.GetX() >= w - 41);
        for (int g = 0; g < 3 && l < 4; ++g)
        {
            float x = WorldMap::GapX(l, g) + 52;
            PlayerMovement q(x - 20, 500, 40, 60);
            q.SetLevel(l);
            q.Jump();
            for (int i = 0; i < 180; ++i)
            {
                q.Update(1.f / 60, false, false, w);
                assert(!q.HasFallen());
            }
            assert(q.IsGrounded());
        }
        std::cout << "Level " << l << ": walk and former pits passed\n";
    }
}
