#include "draw.hpp"
void draw::line(point a, point b, TGAImage &image, TGAColor color) {
  const auto sx = std::min(a.x, b.x);
  const auto sy = std::min(a.y, b.y);

  const auto dx = static_cast<double>(b.x - a.x);
  const auto dy = static_cast<double>(b.y - a.y);

  const double step = 1.0 / std::max(std::abs(dx), std::abs(dy));

  for (auto s = 0.0; s < 1.0; s += step) {
    image.set(static_cast<int>(a.x + dx * s), static_cast<int>(a.y + dy * s),
              color);
  }
}
