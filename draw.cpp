#include "draw.hpp"
#include <print>

void draw::line(point a, point b, TGAImage &image, TGAColor color)
{
    const auto sx = std::min( a.x, b.x );
    const auto ex = std::max( a.x, b.x );
    const auto sy = a.x < b.x ? a.y : b.y;
    const auto ey = a.x < b.x ? b.y : a.y;
    const auto dx = static_cast<double>( ex - sx );
    const auto dy = static_cast<double>( ey - sy );
    const double step = 1.0 / std::max( std::abs(dx), std::abs(dy) );

    std::print( "{}, {} -> {}, {}\n", a.x, a.y, b.x, b.y );

    for( auto s = 0.0; s < 1.0; s += step )
    {
        std::print( "{}, {}\n", sx + dx * s, sy + dy * s );
        image.set(
            static_cast<int>( sx + dx * s ),
            static_cast<int>( sy + dy * s ),
            color
        );
    }
}
