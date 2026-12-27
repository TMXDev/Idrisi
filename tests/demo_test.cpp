// Portable deterministic demo checks. Not yet executed.
#include "../logic/demo_game.hpp"
#include <cassert>

int main() {
    idrisi_demo::Game g;
    idris::Keys k{};
    g.tick(k);
    assert(g.x == 64 && g.y == 32 && g.score == 0);
    k.down = idrisi_demo::Left | idrisi_demo::Right | idrisi_demo::Up | idrisi_demo::Down;
    g.tick(k);
    assert(g.x == 64 && g.y == 32);
    k.down = idrisi_demo::Left | idrisi_demo::Up;
    for (int i = 0; i < 100; ++i) g.tick(k);
    assert(g.x == 2 && g.y == 8);
    g.x = 16; g.y = 14; g.target = 0; g.score = 0; k.down = 0;
    g.tick(k);
    assert(g.score == 1 && g.target == 1);
    idris::Frame f{};
    g.draw(f);
    assert((f[0] & (1u << 6)) != 0);
    assert((f[128 + 16] & (1u << 6)) != 0);
    assert((f[2] & (1u << 2)) != 0);
    g.score = 255; g.target = 0; g.x = 16; g.y = 14;
    g.tick(k);
    assert(g.score == 255 && g.target == 1);
    
}