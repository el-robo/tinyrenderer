#pragma once

#include "tgaimage.h"
#include <functional>

namespace draw
{
    struct point
    {
        int x;
        int y;
        double depth;
    };

    struct triangle_weight
    {
        double a, b, c;
    };

    using depth_buffer = std::vector< double >;

    struct triangle_points
    {
        point a, b, c;
    };

    auto make_depth_buffer( size_t width, size_t height ) -> depth_buffer;
    void line( const point &a, const point &b, TGAImage &image, TGAColor color, depth_buffer &depth );
    void triangle( const triangle_points &triangle, TGAImage &image, TGAColor color, depth_buffer &depth );
    void fill( const triangle_points &triangle, TGAImage &image, TGAColor color, depth_buffer &depth );
    void fill( const triangle_points &triangle, TGAImage &image, TGAColor color_a, TGAColor color_b, TGAColor color_c, depth_buffer &depth );

    using shader = std::function< TGAColor( const triangle_points &triangle, point, triangle_weight ) >;
    void render( const triangle_points &triangle, const shader &, TGAImage &image, depth_buffer &depth );
}
