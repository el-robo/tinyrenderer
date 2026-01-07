#include "draw.hpp"
#include <cmath>
#include <print>

namespace draw
{
    inline int round( double v )
    {
        return static_cast< int >( std::floor( v + 0.5 ) );
    }

    void line( const point &a, const point &b, TGAImage &image, TGAColor color)
    {
        const auto sx = std::min( a.x, b.x );
        const auto ex = std::max( a.x, b.x );
        const auto sy = a.x < b.x ? a.y : b.y;
        const auto ey = a.x < b.x ? b.y : a.y;
        const auto dx = static_cast<double>( ex - sx );
        const auto dy = static_cast<double>( ey - sy );
        const double step = 1.0 / std::max( std::abs(dx), std::abs(dy) );

        for( auto s = 0.0; s < 1.0; s += step )
        {
            std::print( "{}, {}\n", sx + dx * s, sy + dy * s );
            image.set(
                round( sx + dx * s ),
                round( sy + dy * s ),
                color
            );
        }

        image.set( ex, ey, color );
    }

    void triangle( const triangle_points &triangle, TGAImage &image, TGAColor color)
    {
        line( triangle.a, triangle.b, image, color );
        line( triangle.b, triangle.c, image, color );
        line( triangle.c, triangle.a, image, color );
    }

}
