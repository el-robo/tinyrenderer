#pragma once

#include "tgaimage.h"
namespace draw
{
    struct point
    {
        int x;
        int y;
        double depth;
    };

    using depth_buffer = std::vector< double >;

    struct triangle_points
    {
        point a, b, c;
    };

    depth_buffer make_depth_buffer( size_t width, size_t height );
    void line( const point &a, const point &b, TGAImage &image, TGAColor color, depth_buffer &depth );
    void triangle( const triangle_points &triangle, TGAImage &image, TGAColor color, depth_buffer &depth );
    void fill( const triangle_points &triangle, TGAImage &image, TGAColor color, depth_buffer &depth );
    void fill( const triangle_points &triangle, TGAImage &image, TGAColor color_a, TGAColor color_b, TGAColor color_c, depth_buffer &depth );
}
