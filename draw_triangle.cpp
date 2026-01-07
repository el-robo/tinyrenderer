#include "tgaimage.h"
#include "draw.hpp"

constexpr TGAColor white { 255, 255, 255, 255 }; // attention, BGRA order
constexpr TGAColor green { 0, 255,   0, 255 };
constexpr TGAColor red { 0, 0, 255, 255 };
constexpr TGAColor blue { 255, 128, 64, 255 };
constexpr TGAColor yellow { 0, 200, 255, 255 };

auto main(int argc, char** argv) -> int
{
	TGAImage image(100, 100, TGAImage::RGB);

    constexpr int ax =  7, ay = 63;
    constexpr int bx = 12, by = 37;
    constexpr int cx = 62, cy = 53;

    draw::line( { ax, ay }, { bx, by }, image, blue );
    draw::line( { cx, cy }, { bx, by }, image, green);
    draw::line( { cx, cy }, { ax, ay }, image, yellow);
    draw::line( { ax, ay }, { cx, cy }, image, red);

    image.set(ax, ay, white);
    image.set(bx, by, white);
    image.set(cx, cy, white);

 	image.write_tga_file("output.tga");
 	return 0;
 }
