// Idrisi portable rendering helpers. Work in progress; not hardware qualified.
#pragma once
#include "idris.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>

namespace idrisi_engine {
    enum class Ink { Off, On, Toggle };
    struct Rect { int x, y, w, h; };
    inline void clear(idris::Frame& f, bool on = false) { f.fill(on ? 0xffu : 0u); }
    inline void pixel(idris::Frame& f, int x, int y, Ink ink = Ink::On) {
    if (x < 0 || x >= 128 || y < 0 || y >= 64) return;
    const auto mask = static_cast<idris::byte>(1u << (y & 7));
    auto& b = f[static_cast<std::size_t>(128 * (y / 8) + x)];
    if (ink == Ink::On) b = static_cast<idris::byte>(b | mask);
    else if (ink == Ink::Off) b = static_cast<idris::byte>(b & ~mask);
    else b = static_cast<idris::byte>(b ^ mask);
    }
    inline bool overlaps(Rect a, Rect b) {
        if (a.w <= 0 || a.h <= 0 || b.w <= 0 || b.h <= 0) return false;
        return std::int64_t(a.x) < std::int64_t(b.x) + b.w &&
        std::int64_t(b.x) < std::int64_t(a.x) + a.w &&
        std::int64_t(a.y) < std::int64_t(b.y) + b.h &&
        std::int64_t(b.y) < std::int64_t(a.y) + a.h;

    }
    inline void fill_rect(idris::Frame& f, Rect r, Ink ink = Ink::On) {
        if (r.w <= 0 || r.h <= 0) return;
        const auto x0 = std::max<std::int64_t>(0, r.x);
        const auto y0 = std::max<std::int64_t>(0, r.y);
        const auto x1 = std::min<std::int64_t>(128, std::int64_t(r.x) + r.w);
        const auto y1 = std::min<std::int64_t>(64, std::int64_t(r.y) + r.h);
        for (auto y = y0; y < y1; ++y)
        for (auto x = x0; x < x1; ++x) pixel(f, int(x), int(y), ink);

    }
    // Row-packed MSB-left bitmap. Source must not alias the frame.
    inline bool blit(idris::Frame& f, int px, int py, int w, int h,
    const idris::byte* src, std::size_t n, bool transparent = true) {
    if (!src || w <= 0 || h <= 0) return false;
    const auto stride = (std::size_t(w) + 7u) / 8u;
if (std::size_t(h) > n / stride) return false;
const auto x0 = std::max<std::int64_t>(0, px);
const auto y0 = std::max<std::int64_t>(0, py);
const auto x1 = std::min<std::int64_t>(128, std::int64_t(px) + w);
const auto y1 = std::min<std::int64_t>(64, std::int64_t(py) + h);
for (auto y = y0; y < y1; ++y)
for (auto x = x0; x < x1; ++x) {
    const auto sx = std::size_t(x - std::int64_t(px));
    const auto sy = std::size_t(y - std::int64_t(py));
    const bool bit = (src[sy * stride + sx / 8u] & (0x80u >> (sx & 7u))) != 0;
    if (bit || !transparent) pixel(f, int(x), int(y), bit ? Ink::On : Ink::Off);

}
return true;
    }
    
}