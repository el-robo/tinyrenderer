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
	draw::depth_buffer depth;

	// {
	//     constexpr draw::triangle_points triangle {
	// 		.a={ .x=7, .y=63 },
	// 		.b={ .x=12, .y=37 },
	// 		.c={ .x=62, .y=53 }
	// 	};

 //        draw::line( triangle.a, triangle.b, image, blue );
 //        draw::line( triangle.c, triangle.b, image, green);
 //        draw::line( triangle.c, triangle.a, image, yellow );
 //        draw::line( triangle.a, triangle.c, image, red );

 //        image.set( triangle.a.x, triangle.a.y, white );
 //        image.set( triangle.b.x, triangle.b.y, white );
 //        image.set( triangle.c.x, triangle.c.y, white );
	// }

	// draw::fill(
 //    	{
 //            .a={ .x=12, .y=36 },
 //            .b={ .x=62, .y=52 },
 //            .c={ .x=62, .y=3 },
 //        },
 //        image, blue
	// );
	//
	auto data = draw::make_draw_stuff(
        image.width(), image.height(),
        [ & ] ( const draw::point &point, const draw::color &color ) -> void {
            image.set( point.x, point.y, color );
        }
    );

	const draw::triangle_points triangle {
       	.a={ .x=7, .y=63 },
        .b={ .x=12, .y=37 },
        .c={ .x=62, .y=53 }
    };

	draw::fill(
	    data,
    	triangle,
        green, blue, red
	);

 	image.write_tga_file("output.tga");
 	return 0;
 }
