#include "draw.hpp"
#include "obj.hpp"
#include "tgaimage.h"
#include <algorithm>
#include <cstdlib>
#include <generator>
#include <print>
#include <ranges>

constexpr TGAColor white { 255, 255, 255, 255 }; // attention, BGRA order
constexpr TGAColor green { 0, 255, 0, 255 };
constexpr TGAColor red { 0, 0, 255, 255 };
constexpr TGAColor blue { 255, 128, 64, 255 };
constexpr TGAColor yellow { 0, 200, 255, 255 };

auto scaled( const obj::vec3 &point, unsigned int half_width, unsigned int half_height ) -> draw::point
{
   	return
    {
        .x = static_cast< int >( (point.x * half_width) + half_width ),
        .y = static_cast< int >( (point.y * half_height) + half_height ),
        .depth = point.z
    };
}

auto scaled_vertex(
    const obj::definition &model, unsigned int index,
    const unsigned int half_width, const unsigned int half_height ) -> draw::point
{
    return scaled( model.vertices[ index ], half_width, half_height );
}

std::generator< draw::triangle_points > faces( const obj::definition &model, const unsigned int half_width, const unsigned int half_height )
{
    for( const auto &face : model.indices | std::views::chunk( 3 ) )
	{
	    co_yield draw::triangle_points
		{
			.a = scaled_vertex( model, face[ 0 ], half_width, half_height ),
			.b = scaled_vertex( model, face[ 1 ], half_width, half_height ),
			.c = scaled_vertex( model, face[ 2 ], half_width, half_height )
		};
	}
}

auto main( int argc, char** argv ) -> int
{
    if( argc <= 1 )
    {
        std::print( "need .obj file to parse\n" );
        return -1;
    }

    obj::definition model;

    if( auto parsed = obj::parse( argv[ 1 ] ) )
    {
        model = parsed.value();
    }
    else
    {
        std::print( "could not load model: {}\n", parsed.error() );
        return -1;
    }

	const auto width = 1080;
	const auto height = 1920;
	const auto half_w = width / 2;
	const auto half_h = height / 2;

	TGAImage image( width, height, TGAImage::RGB );
	auto depth_buffer = draw::make_depth_buffer( width, height );

	const auto get_x = []( const obj::vec3 &p ) -> double { return p.x; };
	const auto get_y = []( const obj::vec3 &p ) -> double { return p.y; };
	const auto min_x = std::ranges::fold_left( model.vertices | std::views::transform( get_x ), 1.0, []( auto a, auto b ){ return std::min( a, b ); } );
	const auto min_y = std::ranges::fold_left( model.vertices | std::views::transform( get_y ), 1.0, []( auto a, auto b ){ return std::min( a, b ); } );
	const auto max_x = std::ranges::fold_left( model.vertices | std::views::transform( get_x ), 0.0, []( auto a, auto b ){ return std::max( a, b ); } );
	const auto max_y = std::ranges::fold_left( model.vertices | std::views::transform( get_y ), 0.0, []( auto a, auto b ){ return std::max( a, b ); } );

	for( const auto &face : faces( model, half_w, half_h ) )
	{
		TGAColor color;
		color.bgra[0] = std::rand() % 255;
		color.bgra[1] = std::rand() % 255;
		color.bgra[2] = std::rand() % 255;

	    draw::fill( face, image, color, depth_buffer );
	}

	image.write_tga_file("output.tga");
	return 0;
}
