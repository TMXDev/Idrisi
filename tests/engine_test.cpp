// Portable engine WIP host tests, not hardware validation.
#include "../logic/engine_wip.hpp"
#include <cassert>
#include <climits>
using namespace idrisi_engine;
int main() {
idris::Frame f{};
idrisi_engine::pixel(f, 0, 0); assert(f[0] == 1);
pixel(f, 0, 0, Ink::Toggle); assert(f[0] == 0);
pixel(f, 127, 63, Ink::On); assert(f[1023] == 0x80);
pixel(f, -1, 0, Ink::On); pixel(f, 128, 64, Ink::On);
assert(f[0] == 0 && f[1023] == 0x80);
clear(f); fill_rect(f, {-2, -2, 4, 4});
assert(f[0] == 3 && f[1] == 3 && f[2] == 0);
assert(overlaps({0, 0, 4, 4}, {3, 3, 2, 2}));
assert(!overlaps({0, 0, 4, 4}, {4, 0, 2, 2}));
assert(overlaps({INT_MAX, 0, 20, 1}, {INT_MAX - 1, 0, 2, 1}));
const idris::byte sprite[] = {0x80u, 0x40u};
clear(f, true); assert(blit(f, 0, 0, 2, 1, sprite, 1, false));
assert((f[0] & 1u) && !(f[1] & 1u) && (f[2] & 1u));
clear(f); assert(blit(f, 127, 63, 2, 2, sprite, 2));
assert(f[1023] == 0x80); const auto before = f;
assert(!blit(f, 0, 0, 2, 2, sprite, 1, false)); assert(f == before);
}
