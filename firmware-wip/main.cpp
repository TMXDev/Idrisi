// Idrisi headless RP2040 compile probe. WIP: do not flash hardware.
// No OLED, flash writes, USB, DMA or shipping firmware is implemented.
#include "pico/stdlib.h"
#include "../logic/demo_game.hpp"
volatile std::uint32_t debug_ticks = 0;
volatile std::uint32_t debug_frame_sum = 0;

int main() {
    idris_demo::Game game{};
    idris::Frame frame{};
    idris::Clock clock{};
    clock.due = time_us_64();
    clock.tick();
    for (;;) {
        sleep_until(from_us_since_boot(clock.due));
        game.tick(idris::Keys{});
        game.draw(frame);
        std::uint32_t sum = 0;
        for (auto b : frame) sum += b;
        debug_frame_sum = sum;
        ++debug_ticks;
        clock.tick();
    }
}