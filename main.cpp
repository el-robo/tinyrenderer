#include "tgaimage.h"

constexpr TGAColor white {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green {  0, 255,   0, 255};
constexpr TGAColor red {  0,   0, 255, 255};
constexpr TGAColor blue {255, 128,  64, 255};
constexpr TGAColor yellow {  0, 200, 255, 255};

void line( int ax, int ay, int bx, int by, TGAImage &image, TGAColor color )
{
    const auto sx = std::min( ax, bx );
    const auto sy = std::min( ay, by );
    const auto dx = static_cast< double >( std::abs( bx - ax ) );
    const auto dy = static_cast< double >( std::abs( by - ay ) );
    const double step = 1.0 / std::max( dx, dy );

    for( auto s = 0.0; s < 1.0; s += step )
    {
        image.set(
            static_cast< int >( sx + dx * s ),
            static_cast< int >( sy + dy * s ),
            color
        );
    }
}


auto main(int argc, char** argv) -> int
{
	TGAImage image(100, 100, TGAImage::RGB);

    constexpr int ax =  7, ay =  3;
    constexpr int bx = 12, by = 37;
    constexpr int cx = 62, cy = 53;

    line(ax, ay, bx, by, image, blue);
    line(cx, cy, bx, by, image, green);
    line(cx, cy, ax, ay, image, yellow);
    line(ax, ay, cx, cy, image, red);

    image.set(ax, ay, white);
    image.set(bx, by, white);
    image.set(cx, cy, white);

	image.write_tga_file("output.tga");
	return 0;
}
