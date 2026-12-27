// Idrisi minimal deterministic demo. Work in progress; untested.
#pragma once
#include "idris.hpp"
namespace idrisi_demo {
    // B1..B4 logical bits; platform maps physical inputs to these.
    constexpr idris::byte Left = 1u, Right = 2u, Up = 4u, Down = 8u;
    struct Game {
        int x = 64, y = 32;
        unsigned target = 0, score = 0;
        int target_x() const { return (target & 1u) ? 110 : 16; }
        int target_y() const { return (target & 2u) ? 54 : 14; }
        // One update per 60 Hz game tick; opposing inputs cancel.
        void tick(idris::Keys keys) {
            x += int(bool(keys.down & Right)) - int(bool(keys.down & Left));
            y += int(bool(keys.down & Down)) - int(bool(keys.down & Up));
            if (x < 2) x = 2; if (x > 125) x = 125;
            if (y < 8) y = 8; if (y > 61) y = 61;
            if (x >= target_x() - 2 && x <= target_x() + 2 &&
                y >= target_y() - 2 && y <= target_y() + 2) {
                target = (target + 1u) & 3u;
                if (score < 255u) ++score;

            }
        }
        void draw(idris::Frame& frame) const {
            frame.fill(0);
            for (int i = 0; i < 128; ++i) { idris::pixel(frame, i, 6); idris::pixel(frame, i, 63); }
            for (int i = 7; i < 63; ++i) { idris::pixel(frame, 0, i); idris::pixel(frame, 127, i); }
            for (int dy = -1; dy <= 1; ++dy)
                for (int dx = -1; dx <= 1; ++dx) idris::pixel(frame, x + dx, y + dy);
            for (int i = -2; i <= 2; ++i) { idris::pixel(frame, target_x() + i, target_y()); idris::pixel(frame, target_x(), target_y() + i); }
            for (unsigned i = 0; i < score && i < 24u; ++i) idris::pixel(frame, 2 + int(i) * 2, 2);

        }
    };
}