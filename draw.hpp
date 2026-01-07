#pragma once

#include "tgaimage.h"
namespace draw
{
    struct point
    {
        int x;
        int y;
    };

    struct triangle_points
    {
        point a, b, c;
    };

    void line( const point &a, const point &b, TGAImage &image, TGAColor color );
    void triangle( const triangle_points &triangle, TGAImage &image, TGAColor color );
}
