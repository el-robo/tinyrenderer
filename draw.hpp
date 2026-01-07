#pragma once

#include "tgaimage.h"
namespace draw
{
    struct point
    {
        int x;
        int y;
    };

    void line( point a, point b, TGAImage &image, TGAColor color );
}
