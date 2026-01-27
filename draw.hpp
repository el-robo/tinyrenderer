#pragma once

#include "tgaimage.h"
#include <cstdint>
#include <functional>

namespace draw
{
    struct point
    {
        int x;
        int y;
        double depth;
    };

    struct dimensions
    {
        int width;
        int height;
    };

    using color = TGAColor;

    struct triangle_weight
    {
        double a, b, c;
    };

    using depth_buffer = std::vector< double >;

    struct triangle_points
    {
        point a, b, c;
    };

    using draw_handler = std::function< void( point, color ) >;
    using shader = std::function< color( const triangle_points &triangle, point, triangle_weight ) >;

    struct draw_stuff
    {
        dimensions size;
        depth_buffer depth;
        draw_handler draw;
    };

    draw_stuff make_draw_stuff( int width, int height, draw_handler draw );

    auto make_depth_buffer( size_t width, size_t height ) -> depth_buffer;

    void line(
        draw_stuff &draw,
        const point &a,
        const point &b,
        color color
    );

    void triangle( draw_stuff &data, const triangle_points &triangle, color color );
    void fill( draw_stuff &data, const triangle_points &triangle, color color );

    void fill(
        draw_stuff &data,
        const triangle_points &triangle,
        color color_a, color color_b, color color_c
    );

    void render( draw_stuff &data, const triangle_points &triangle, const shader & );
}
