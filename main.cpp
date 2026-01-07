#include "draw.hpp"
#include "obj.hpp"
#include "tgaimage.h"
#include <algorithm>
#include <print>
#include <ranges>

constexpr TGAColor white { 255, 255, 255, 255 }; // attention, BGRA order
constexpr TGAColor green { 0, 255,   0, 255 };
constexpr TGAColor red { 0, 0, 255, 255 };
constexpr TGAColor blue { 255, 128, 64, 255 };
constexpr TGAColor yellow { 0, 200, 255, 255 };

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

	TGAImage image( 1080, 1920, TGAImage::RGB );

	const auto w = image.width();
	const auto h = image.height();
	const auto half_w = w / 2;
	const auto half_h = h / 2;

	const auto get_x = []( const obj::vec3 &p ) { return p.x; };
	const auto get_y = []( const obj::vec3 &p ) { return p.y; };
	const auto min_x = std::ranges::fold_left( model.vertices | std::views::transform( get_x ), 1.0, []( auto a, auto b ){ return std::min( a, b ); } );
	const auto min_y = std::ranges::fold_left( model.vertices | std::views::transform( get_y ), 1.0, []( auto a, auto b ){ return std::min( a, b ); } );
	const auto max_x = std::ranges::fold_left( model.vertices | std::views::transform( get_x ), 0.0, []( auto a, auto b ){ return std::max( a, b ); } );
	const auto max_y = std::ranges::fold_left( model.vertices | std::views::transform( get_y ), 0.0, []( auto a, auto b ){ return std::max( a, b ); } );

	const auto scaled = [ & ]( const obj::vec3 &point ) -> draw::point
	{
    	return
        {
            .x = static_cast< int >( point.x * half_w + half_w ),
            .y = static_cast< int >( point.y * half_h + half_h )
        };
	};

	const auto scaled_vertex = [ & ]( unsigned int index )
	{
	    return scaled( model.vertices[ index ] );
	};

	for( const auto &face : model.indices | std::views::chunk( 3 ) )
	{
	    draw::line( scaled_vertex( face[ 0 ] ), scaled_vertex( face[ 1 ] ), image, red );
	    draw::line( scaled_vertex( face[ 1 ] ), scaled_vertex( face[ 2 ] ), image, red );
	    draw::line( scaled_vertex( face[ 2 ] ), scaled_vertex( face[ 0 ] ), image, red );
	}

	for( auto &vertex : model.vertices )
	{
	    const auto point = scaled( vertex );
	    image.set( point.x, point.y, yellow );
	}

	image.write_tga_file("output.tga");
	return 0;
}
