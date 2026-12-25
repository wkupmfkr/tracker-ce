#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace waveformGrid {
inline int pixel(int position, int start, int width) {
    if (width <= 0 || position < start || position > start + width) return -1;
    return int(int64_t(position - start) * 599 / width);
}
inline int packed(double duration, double tempo, int start, int width) {
    if (!std::isfinite(duration) || !std::isfinite(tempo) || duration <= 0 || tempo <= 0 || width <= 0) return 0;
    const double visible = duration * width / 65535.0;
    double seconds = 15.0 / tempo;
    while (seconds * 600.0 / visible < 12.0) seconds *= 2;
    const double begin = duration * start / 65535.0;
    const double first = (std::ceil(begin / seconds - 1e-9) * seconds - begin) * 600.0 / visible;
    if (first >= 600) return 0;
    return (int(std::min(seconds * 600.0 / visible, 601.0) * 16) << 16) | int(std::max(first, 0.0) * 16);
}
}
